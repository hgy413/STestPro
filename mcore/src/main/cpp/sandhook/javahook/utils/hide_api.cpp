//
// Created by swift on 2019/1/21.
//
#include "../includes/hide_api.h"
#include "../includes/arch.h"
#include "../includes/elf_util.h"
#include "../includes/log.h"
#include "../includes/utils.h"
#include "../includes/trampoline_manager.h"
#include "../includes/art_runtime.h"
#include "sandhook_native.h"

#include <unordered_set>
#include <mutex>

extern int SDK_INT;

extern "C" {
    void* jitCompilerHandle = nullptr;
    bool (*jitCompileMethod)(void*, void*, void*, bool) = nullptr;
    bool (*jitCompileMethodQ)(void*, void*, void*, bool, bool) = nullptr;

    void (*innerSuspendVM)() = nullptr;
    void (*innerResumeVM)() = nullptr;

    void (*ScopedSuspendAllConstructor)(void *handle, const char *cause, bool long_suspend) = nullptr;
    void (*ScopedSuspendAllDestructor)(void *handle) = nullptr;

    jobject (*addWeakGlobalRef)(JavaVM *, void *, void *) = nullptr;

    art::jit::JitCompiler** globalJitCompileHandlerAddr = nullptr;

    //for Android Q
    void (**origin_jit_update_options)(void *) = nullptr;

    void (*profileSaver_ForceProcessProfiles)() = nullptr;

    //for Android R
    void *jniIdManager = nullptr;
    ArtMethod *(*origin_DecodeArtMethodId)(void *thiz, jmethodID jmethodId) = nullptr;
    ArtMethod *replace_DecodeArtMethodId(void *thiz, jmethodID jmethodId) {
        jniIdManager = thiz;
        return origin_DecodeArtMethodId(thiz, jmethodId);
    }

    std::unordered_set<ArtMethod*> pending_methods;
    std::mutex pending_mutex;
    void addPendingHookNative(ArtMethod *method) {
        std::unique_lock<std::mutex> lk(pending_mutex);
        pending_methods.insert(method);
    }

    bool isPending(ArtMethod* method) {
        std::unique_lock<std::mutex> lk(pending_mutex);
        return pending_methods.erase(method);
    }

    bool (*origin_ShouldUseInterpreterEntrypoint)(ArtMethod *artMethod, const void* quick_code) = nullptr;
    bool replace_ShouldUseInterpreterEntrypoint(ArtMethod *artMethod, const void* quick_code) {
        if ((SandHook::TrampolineManager::get().methodHooked(artMethod) || isPending(artMethod)) && quick_code != nullptr) {
            return false;
        }
        return origin_ShouldUseInterpreterEntrypoint(artMethod, quick_code);
    }

    int hook_hidden_api(){
        return 0;
    }

    // paths
    const char* art_lib_path;
    const char* jit_lib_path;

    JavaVM* jvm;

    void *(*hook_native)(void* origin, void *replace) = SandInlineHook;

    void (*class_init_callback)(void*) = nullptr;

    void (*backup_fixup_static_trampolines)(void *, void *) = nullptr;

    void (*backup_fixup_static_trampolines_with_thread)(void *, void *, void*) = nullptr;

    void *(*backup_mark_class_initialized)(void *, void *, uint32_t *) = nullptr;

    void (*backup_update_methods_code)(void *, ArtMethod *, const void *) = nullptr;

    void* (*make_initialized_classes_visibly_initialized_)(void*, void*, bool) = nullptr;

    void* runtime_instance_ = nullptr;

    void *class_linker_ = nullptr;

    inline int find_offset(void *hay, int size, size_t needle) {
        for (int i = 0; i < size; i += 2) {
            auto current = reinterpret_cast<size_t *>(reinterpret_cast<char *>(hay) + i);
            if (*current == needle) {
                return i;
            }
        }
        return -1;
    }

    void initHideApi(JNIEnv* env) {

        env->GetJavaVM(&jvm);

        if (BYTE_POINT == 8) {
            if (SDK_INT >= ANDROID_Q) {
                art_lib_path = "/lib64/libart.so";
                jit_lib_path = "/lib64/libart-compiler.so";
            } else {
                art_lib_path = "/system/lib64/libart.so";
                jit_lib_path = "/system/lib64/libart-compiler.so";
            }
        } else {
            if (SDK_INT >= ANDROID_Q) {
                art_lib_path = "/lib/libart.so";
                jit_lib_path = "/lib/libart-compiler.so";
             } else {
                art_lib_path = "/system/lib/libart.so";
                jit_lib_path = "/system/lib/libart-compiler.so";
            }
        }

        //init compile
        if (SDK_INT >= ANDROID_N) {
            if (SDK_INT >= ANDROID_R) {
                globalJitCompileHandlerAddr = reinterpret_cast<art::jit::JitCompiler **>(getSymCompat(art_lib_path, "_ZN3art3jit3Jit13jit_compiler_E"));
            } else {
                globalJitCompileHandlerAddr = reinterpret_cast<art::jit::JitCompiler **>(getSymCompat(art_lib_path, "_ZN3art3jit3Jit20jit_compiler_handle_E"));
            }
            if (SDK_INT >= ANDROID_Q) {
                jitCompileMethodQ = reinterpret_cast<bool (*)(void *, void *, void *, bool,
                                                         bool)>(getSymCompat(jit_lib_path, "jit_compile_method"));
            } else {
                jitCompileMethod = reinterpret_cast<bool (*)(void *, void *, void *,
                                                             bool)>(getSymCompat(jit_lib_path,
                                                                                 "jit_compile_method"));
            }
            auto jit_load = getSymCompat(jit_lib_path, "jit_load");
            if (jit_load) {
                if (SDK_INT >= ANDROID_Q) {
                    // Android 10：void* jit_load()
                    // Android 11: JitCompilerInterface* jit_load()
                    jitCompilerHandle = reinterpret_cast<void*(*)()>(jit_load)();
                } else {
                    // void* jit_load(bool* generate_debug_info)
                    bool generate_debug_info = false;
                    jitCompilerHandle = reinterpret_cast<void*(*)(void*)>(jit_load)(&generate_debug_info);
                }
            } else {
                jitCompilerHandle = getGlobalJitCompiler();
            }

            if (jitCompilerHandle != nullptr) {
                art::CompilerOptions* compilerOptions = getCompilerOptions(
                        reinterpret_cast<art::jit::JitCompiler *>(jitCompilerHandle));
                disableJitInline(compilerOptions);
            }

        }


        //init suspend
        innerSuspendVM = reinterpret_cast<void (*)()>(getSymCompat(art_lib_path,
                                                                         "_ZN3art3Dbg9SuspendVMEv"));
        innerResumeVM = reinterpret_cast<void (*)()>(getSymCompat(art_lib_path,
                                                                        "_ZN3art3Dbg8ResumeVMEv"));

        ScopedSuspendAllConstructor = (void (*)(void *, const char *, bool))getSymCompat(
                art_lib_path, "_ZN3art16ScopedSuspendAllC1EPKcb");
        ScopedSuspendAllDestructor = (void (*)(void *))getSymCompat(art_lib_path, "_ZN3art16ScopedSuspendAllD1Ev");


        //init for getObject & JitCompiler
        const char* add_weak_ref_sym;
        if (SDK_INT < ANDROID_M) {
            add_weak_ref_sym = "_ZN3art9JavaVMExt22AddWeakGlobalReferenceEPNS_6ThreadEPNS_6mirror6ObjectE";
        } else if (SDK_INT < ANDROID_N) {
            add_weak_ref_sym = "_ZN3art9JavaVMExt16AddWeakGlobalRefEPNS_6ThreadEPNS_6mirror6ObjectE";
        } else  {
            add_weak_ref_sym = SDK_INT <= ANDROID_N2
                                           ? "_ZN3art9JavaVMExt16AddWeakGlobalRefEPNS_6ThreadEPNS_6mirror6ObjectE"
                                           : "_ZN3art9JavaVMExt16AddWeakGlobalRefEPNS_6ThreadENS_6ObjPtrINS_6mirror6ObjectEEE";
        }

        addWeakGlobalRef = reinterpret_cast<jobject (*)(JavaVM *, void *,
                                                   void *)>(getSymCompat(art_lib_path, add_weak_ref_sym));

        if (SDK_INT >= ANDROID_Q) {
            origin_jit_update_options = reinterpret_cast<void (**)(void *)>(getSymCompat(art_lib_path, "_ZN3art3jit3Jit20jit_update_options_E"));
            if (origin_jit_update_options == nullptr) {
                origin_jit_update_options = reinterpret_cast<void (**)(void *)>(getSymCompat(art_lib_path, "_ZN3art3jit3Jit19jit_update_options_E"));
            }
        }

        if (SDK_INT > ANDROID_N) {
            profileSaver_ForceProcessProfiles = reinterpret_cast<void (*)()>(getSymCompat(art_lib_path, "_ZN3art12ProfileSaver20ForceProcessProfilesEv"));
        }

        if (SDK_INT >= ANDROID_R && hook_native) {
            const char *symbol_decode_method = sizeof(void*) == 8 ? "_ZN3art3jni12JniIdManager15DecodeGenericIdINS_9ArtMethodEEEPT_m" : "_ZN3art3jni12JniIdManager15DecodeGenericIdINS_9ArtMethodEEEPT_j";
            void *decodeArtMethod = getSymCompat(art_lib_path, symbol_decode_method);
            if (art_lib_path != nullptr && decodeArtMethod != nullptr) {
                origin_DecodeArtMethodId = reinterpret_cast<ArtMethod *(*)(void *,
                                                                           jmethodID)>(hook_native(
                        decodeArtMethod,
                        reinterpret_cast<void *>(replace_DecodeArtMethodId)));
            }
            void *shouldUseInterpreterEntrypoint = getSymCompat(art_lib_path,"_ZN3art11ClassLinker30ShouldUseInterpreterEntrypointEPNS_9ArtMethodEPKv");
            if (shouldUseInterpreterEntrypoint == nullptr) {
                //修复安卓14
                shouldUseInterpreterEntrypoint = getSymCompat(art_lib_path,"_ZN3art11interpreter29ShouldStayInSwitchInterpreterEPNS_9ArtMethodE");
            }
            if (shouldUseInterpreterEntrypoint != nullptr) {
                origin_ShouldUseInterpreterEntrypoint = reinterpret_cast<bool (*)(ArtMethod *,
                                                                                  const void *)>(hook_native(
                        shouldUseInterpreterEntrypoint,
                        reinterpret_cast<void *>(replace_ShouldUseInterpreterEntrypoint)));
//                __android_log_print(
//                        ANDROID_LOG_INFO,
//                        "V++",
//                        "origin_ShouldUseInterpreterEntrypoint: %p",
//                        origin_ShouldUseInterpreterEntrypoint);
            }
        }

        if (SDK_INT >= ANDROID_Q && hook_native) {
            if (void* hidden_api = getSymCompat(art_lib_path, "_ZN3art9hiddenapi6detail28ShouldDenyAccessToMemberImplINS_9ArtMethodEEEbPT_NS0_7ApiListENS0_12AccessMethodE")) {
                hook_native(hidden_api, reinterpret_cast<void*>(hook_hidden_api));
            }
            if (void* hidden_api = getSymCompat(art_lib_path, "_ZN3art9hiddenapi6detail28ShouldDenyAccessToMemberImplINS_8ArtFieldEEEbPT_NS0_7ApiListENS0_12AccessMethodE")) {
                hook_native(hidden_api, reinterpret_cast<void*>(hook_hidden_api));
            }

        }

        if (SDK_INT == ANDROID_P && hook_native) {
            if (void* hidden_api = getSymCompat(art_lib_path, "_ZN3art9hiddenapi6detail19GetMemberActionImplINS_9ArtMethodEEENS0_6ActionEPT_NS_20HiddenApiAccessFlags7ApiListES4_NS0_12AccessMethodE")) {
                hook_native(hidden_api, reinterpret_cast<void*>(hook_hidden_api));
            }
            if (void* hidden_api = getSymCompat(art_lib_path, "_ZN3art9hiddenapi6detail19GetMemberActionImplINS_8ArtFieldEEENS0_6ActionEPT_NS_20HiddenApiAccessFlags7ApiListES4_NS0_12AccessMethodE")) {
                hook_native(hidden_api, reinterpret_cast<void*>(hook_hidden_api));
            }
        }

        make_initialized_classes_visibly_initialized_ = reinterpret_cast<void* (*)(void*, void*, bool)>(
                getSymCompat(art_lib_path, "_ZN3art11ClassLinker40MakeInitializedClassesVisiblyInitializedEPNS_6ThreadEb"));
//        __android_log_print(
//                ANDROID_LOG_INFO,
//                "V++",
//                "make_initialized_classes_visibly_initialized_: %p",
//                make_initialized_classes_visibly_initialized_);

        runtime_instance_ = *reinterpret_cast<void**>(getSymCompat(art_lib_path, "_ZN3art7Runtime9instance_E"));
//        __android_log_print(ANDROID_LOG_INFO, "V++", "runtime_instance_: %p",runtime_instance_);

        //偏移安卓14有点问题
        JavaVM* javaVM;
        env->GetJavaVM(&javaVM);
        size_t javaVMOffSet = find_offset(runtime_instance_,2000,reinterpret_cast<intptr_t>(javaVM));
//        __android_log_print(ANDROID_LOG_INFO, "V++", "javaVMOffSet: %d", javaVMOffSet);

        bool has_smaller_irt = getSymCompat(art_lib_path,"_ZN3art17SmallIrtAllocator10DeallocateEPNS_8IrtEntryE") != 0;
//        __android_log_print(ANDROID_LOG_INFO, "V++", "has_smaller_irt: %d", has_smaller_irt);

        long pl = -24LL;
        if ( SDK_INT < ANDROID_Q ){
            pl = -16LL;
        }
        if ( has_smaller_irt || SDK_INT > 33 ){
            pl = -32LL;
        }else{
            pl = -24LL;
        }

        if(javaVMOffSet > 0){
            //intptr_t  class_linker_addr = reinterpret_cast<intptr_t>(runtime_instance_) + javaVMOffSet - sizeof(void*) * 3;
            intptr_t  class_linker_addr = reinterpret_cast<intptr_t>(runtime_instance_) + javaVMOffSet + pl;

            class_linker_ = *((void**)class_linker_addr);

//            __android_log_print(ANDROID_LOG_INFO, "V++", "class_linker_addr: %ld", class_linker_addr);
        }

    }

    bool canCompile() {
        if (SDK_INT >= ANDROID_R)
            return false;
        if (getGlobalJitCompiler() == nullptr) {
            LOGE("JIT not init!");
            return false;
        }
        JNIEnv *env;
        jvm->GetEnv(reinterpret_cast<void **>(&env), JNI_VERSION_1_6);
        return getBooleanFromJava(env, "com/swift/sandhook/SandHookConfig",
                                  "compiler");
    }

    bool compileMethod(void* artMethod, void* thread) {
        if (jitCompilerHandle == nullptr)
            return false;
        if (!canCompile()) return false;

        //backup thread flag and state because of jit compile function will modify thread state
        uint32_t old_flag_and_state = *((uint32_t *) thread);
        bool ret;
        if (SDK_INT >= ANDROID_Q) {
            if (jitCompileMethodQ == nullptr) {
                return false;
            }
            ret = jitCompileMethodQ(jitCompilerHandle, artMethod, thread, false, false);
        } else {
            if (jitCompileMethod == nullptr) {
                return false;
            }
            ret= jitCompileMethod(jitCompilerHandle, artMethod, thread, false);
        }
        memcpy(thread, &old_flag_and_state, 4);
        return ret;
    }

    void suspendVM(void* handle) {
        if (innerSuspendVM == nullptr || innerResumeVM == nullptr) {
            if (handle != nullptr) {
                ScopedSuspendAllConstructor(handle, TAG, true);
            }
        } else {
            innerSuspendVM();
        }
    }

    void resumeVM(void* handle) {
        if (innerSuspendVM == nullptr || innerResumeVM == nullptr) {
            if (handle != nullptr) {
                ScopedSuspendAllDestructor(handle);
            }
        } else {
            innerResumeVM();
        }
    }

    bool canGetObject() {
        return addWeakGlobalRef != nullptr;
    }

    void *getCurrentThread() {
        return __get_tls()[TLS_SLOT_ART_THREAD];
    }

    jobject getJavaObject(JNIEnv* env, void* thread, void* address) {
        if (addWeakGlobalRef == nullptr)
            return nullptr;

        jobject object = addWeakGlobalRef(jvm, thread, address);
        if (object == nullptr)
            return nullptr;

        jobject result = env->NewLocalRef(object);
        env->DeleteWeakGlobalRef(object);

        return result;
    }

    art::jit::JitCompiler* getGlobalJitCompiler() {
        if (SDK_INT < ANDROID_N)
            return nullptr;
        if (globalJitCompileHandlerAddr == nullptr)
            return nullptr;
        return *globalJitCompileHandlerAddr;
    }

    art::CompilerOptions* getCompilerOptions(art::jit::JitCompiler* compiler) {
        if (compiler == nullptr)
            return nullptr;
        return compiler->compilerOptions.get();
    }

    art::CompilerOptions* getGlobalCompilerOptions() {
        return getCompilerOptions(getGlobalJitCompiler());
    }

    bool disableJitInline(art::CompilerOptions* compilerOptions) {
        if (compilerOptions == nullptr)
            return false;
        size_t originOptions = compilerOptions->getInlineMaxCodeUnits();
        //maybe a real inlineMaxCodeUnits
        if (originOptions > 0 && originOptions <= 1024) {
            compilerOptions->setInlineMaxCodeUnits(0);
            return true;
        } else {
            return false;
        }
    }

    void* getInterpreterBridge(bool isNative) {
        SandHook::ElfImg libart(art_lib_path);
        if (isNative) {
            return reinterpret_cast<void *>(libart.getSymbAddress("art_quick_generic_jni_trampoline"));
        } else {
            return reinterpret_cast<void *>(libart.getSymbAddress("art_quick_to_interpreter_bridge"));
        }
    }

    //to replace jit_update_option
    void fake_jit_update_options(void* handle) {
        //do nothing
        LOGW("android q: art request update compiler options");
        return;
    }

    bool replaceUpdateCompilerOptionsQ() {
        if (SDK_INT < ANDROID_Q)
            return false;
        if (origin_jit_update_options == nullptr
            || *origin_jit_update_options == nullptr)
            return false;
        *origin_jit_update_options = fake_jit_update_options;
        return true;
    }

    bool forceProcessProfiles() {
        if (profileSaver_ForceProcessProfiles == nullptr)
            return false;
        profileSaver_ForceProcessProfiles();
        return true;
    }

    void replaceFixupStaticTrampolines(void *thiz, void *clazz_ptr) {
        backup_fixup_static_trampolines(thiz, clazz_ptr);
        if (class_init_callback) {
            class_init_callback(clazz_ptr);
        }
    }

    void replaceFixupStaticTrampolinesWithThread(void *thiz, void* self, void *clazz_ptr) {
        backup_fixup_static_trampolines_with_thread(thiz, self, clazz_ptr);
        if (class_init_callback) {
            class_init_callback(clazz_ptr);
        }
    }

    void *replaceMarkClassInitialized(void * thiz, void * self, uint32_t * clazz_ptr) {
        auto result = backup_mark_class_initialized(thiz, self, clazz_ptr);
        if (class_init_callback) {
            class_init_callback(reinterpret_cast<void*>(*clazz_ptr));
        }
        return result;
    }

    void replaceUpdateMethodsCode(void *thiz, ArtMethod * artMethod, const void *quick_code) {
        if (SandHook::TrampolineManager::get().methodHooked(artMethod)) {
            return; //skip
        }
        backup_update_methods_code(thiz, artMethod, quick_code);
    }

    void MakeInitializedClassVisibilyInitialized(void* self){
        if(make_initialized_classes_visibly_initialized_) {
            make_initialized_classes_visibly_initialized_(class_linker_, self, true);
        }
    }

    bool hookClassInit(void(*callback)(void*)) {
        if (SDK_INT >= ANDROID_R) {
            void *symMarkClassInitialized = getSymCompat(art_lib_path,
                                                           "_ZN3art11ClassLinker20MarkClassInitializedEPNS_6ThreadENS_6HandleINS_6mirror5ClassEEE");
            if (symMarkClassInitialized == nullptr || hook_native == nullptr){
                LOGW("symMarkClassInitialized has not found,hook_native:%p",hook_native);
                return false;
            }


            void *symUpdateMethodsCode = getSymCompat(art_lib_path,
                                                         "_ZN3art15instrumentation15Instrumentation21UpdateMethodsCodeImplEPNS_9ArtMethodEPKv");
            if (symUpdateMethodsCode == nullptr || hook_native == nullptr){
                LOGW("symUpdateMethodsCode has not found,hook_native:%p",hook_native);
                return false;
            }

            backup_mark_class_initialized = reinterpret_cast<void *(*)(void *, void *, uint32_t*)>(hook_native(
                    symMarkClassInitialized, (void *) replaceMarkClassInitialized));

            backup_update_methods_code = reinterpret_cast<void (*)(void *, ArtMethod *, const void*)>(hook_native(
                    symUpdateMethodsCode, (void *) replaceUpdateMethodsCode));

            make_initialized_classes_visibly_initialized_ = reinterpret_cast<void* (*)(void*, void*, bool)>(
                    getSymCompat(art_lib_path, "_ZN3art11ClassLinker40MakeInitializedClassesVisiblyInitializedEPNS_6ThreadEb"));

            if (void *symFixupStaticTrampolines = getSymCompat(art_lib_path,
                                                               "_ZN3art11ClassLinker22FixupStaticTrampolinesENS_6ObjPtrINS_6mirror5ClassEEE"))
                backup_fixup_static_trampolines = reinterpret_cast<void (*)(void *, void *)>(hook_native(
                        symFixupStaticTrampolines, (void *) replaceFixupStaticTrampolines));

            if (void *symFixupStaticTrampolinesWithThread = getSymCompat(art_lib_path,
                                                                         "_ZN3art11ClassLinker22FixupStaticTrampolinesEPNS_6ThreadENS_6ObjPtrINS_6mirror5ClassEEE"))
                backup_fixup_static_trampolines_with_thread = reinterpret_cast<void (*)(void *,void *, void*)>(hook_native(
                        symFixupStaticTrampolinesWithThread, (void *) replaceFixupStaticTrampolinesWithThread));

            if (backup_mark_class_initialized && backup_update_methods_code && (backup_fixup_static_trampolines_with_thread || backup_fixup_static_trampolines)) {
                class_init_callback = callback;
                return true;
            } else {
                return false;
            }
        } else {
            void *symFixupStaticTrampolines = getSymCompat(art_lib_path,
                                                           "_ZN3art11ClassLinker22FixupStaticTrampolinesENS_6ObjPtrINS_6mirror5ClassEEE");

            if (symFixupStaticTrampolines == nullptr) {
                //huawei lon-al00 android 7.0 api level 24
                symFixupStaticTrampolines = getSymCompat(art_lib_path,
                                                         "_ZN3art11ClassLinker22FixupStaticTrampolinesEPNS_6mirror5ClassE");
            }
            if (symFixupStaticTrampolines == nullptr || hook_native == nullptr)
                return false;
            backup_fixup_static_trampolines = reinterpret_cast<void (*)(void *,
                                                                        void *)>(hook_native(
                    symFixupStaticTrampolines, (void *) replaceFixupStaticTrampolines));
            if (backup_fixup_static_trampolines) {
                class_init_callback = callback;
                return true;
            } else {
                return false;
            }
        }
    }

    JNIEnv *getEnv() {
        JNIEnv *env;
        jvm->GetEnv(reinterpret_cast<void **>(&env), JNI_VERSION_1_6);
        return env;
    }

    JNIEnv *attachAndGetEvn() {
        JNIEnv *env = getEnv();
        if (env == nullptr) {
            jvm->AttachCurrentThread(&env, nullptr);
        }
        return env;
    }

    static bool isIndexId(jmethodID mid) {
        return (reinterpret_cast<uintptr_t>(mid) % 2) != 0;
    }

    ArtMethod* getArtMethod(JNIEnv *env, jobject method) {
        jmethodID methodId = env->FromReflectedMethod(method);
        if (SDK_INT >= ANDROID_R && isIndexId(methodId)) {
            if (origin_DecodeArtMethodId == nullptr || jniIdManager == nullptr) {
                auto res = callStaticMethodAddr(env, "com/swift/sandhook/SandHook", "getArtMethod",
                                                "(Ljava/lang/reflect/Member;)J", method);
                return reinterpret_cast<ArtMethod *>(res);
            } else {
                return origin_DecodeArtMethodId(jniIdManager, methodId);
            }
        } else {
            return reinterpret_cast<ArtMethod *>(methodId);
        }
    }

}

