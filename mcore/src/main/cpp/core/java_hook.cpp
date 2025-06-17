//
// VirtualApp Native Project
//
#include "java_hook.h"
#include "syscall_hook.h"
#include "sk_jni.h"
#include "xdl.h"
#include "chetoCalc.h"

PatchEnv patchEnv;

static int g_api_level;

static bool isIndexId(jmethodID mid) {
    return (reinterpret_cast<uintptr_t>(mid) % 2) != 0;
}

jmethodID getArtMethod(JNIEnv *env, jobject jmethod) {
    jmethodID methodId = env->FromReflectedMethod(jmethod);
    if (g_api_level >= ANDROID_R && isIndexId(methodId)) {
        methodId = reinterpret_cast<jmethodID>(env->CallStaticLongMethod(nativeEngineClass,
                                                                         patchEnv.method_getArtMethod,
                                                                         jmethod));
    }
    return methodId;
}

jstring new_nativeLoad(JNIEnv *env, jclass clazz, jstring _file, jobject classLoader, jobject _ld) {
    ScopeUtfString orig_path(_file);
    if (orig_path.c_str() != nullptr) {
        RLOGE("new_nativeLoad: %s", orig_path.c_str());
    }
    jstring ret = patchEnv.orig_nativeLoad(env, clazz, _file, classLoader, _ld);

    const char *targetSoName = "libgame-SSM-GooglePlay-Gold-Release-Module-949.so";
    if (orig_path.c_str() != nullptr && strstr(orig_path.c_str(), targetSoName)) {
        void *handle = xdl_open(targetSoName, XDL_DEFAULT);
        RLOGE("new_nativeLoad: xdl_open handle: %p", handle);
        xdl_info_t info;
        memset(&info, 0, sizeof(xdl_info_t));
        xdl_info(handle, XDL_DI_DLINFO, &info);
        auto so_base = reinterpret_cast<u_int64_t>(info.dli_fbase);
        if (so_base != 0) {
            if (cheto == nullptr) {
                cheto = new chetoCalc(0, 0);// 先TMD初始化吧
            }
            cheto->mCGF->mCGD->sobase = so_base;
            cheto->mCGF->mCGD->soname = targetSoName;
            cheto->mDebug->hookSys();
            RLOGE("sobase: 0x%lx, soname:%s", cheto->mCGF->mCGD->sobase, cheto->mCGF->mCGD->soname.c_str());
        }
    }
    return ret;
}

void mark() {
    // Do nothing
};

void measureNativeOffset(JNIEnv *env, jobject nativeMark, bool isArt) {

    jmethodID markMethod = getArtMethod(env, nativeMark);

    auto start = (size_t) markMethod;
    auto target = (size_t) mark;

    if (isArt && patchEnv.art_work_around_app_jni_bugs) {
        target = (size_t) patchEnv.art_work_around_app_jni_bugs;
    }

    int offset = 0;
    bool found = false;
    while (true) {
        if (*((size_t *) (start + offset)) == target) {
            found = true;
            break;
        }
        offset += 4;
        if (offset >= 100) {
            ALOGE("Error: Cannot find the jni function offset.");
            break;
        }
    }
    if (found) {
        patchEnv.native_offset = offset;
        if (!isArt) {
            patchEnv.native_offset += (sizeof(int) + sizeof(void *));
        }
    }
}

void artSetJNIFunction(jmethodID method, void *jniFunction) {
    void **funPtr = (void **) (reinterpret_cast<size_t>(method) + patchEnv.native_offset);
    *funPtr = jniFunction;
}

void *artGetJNIFunction(jmethodID method) {
    void **funPtr = (void **) (reinterpret_cast<size_t>(method) + patchEnv.native_offset);
    return *funPtr;
}


void hookJNIMethod(jmethodID method, void *new_jni_func, void **orig_jni_func) {
    *orig_jni_func = artGetJNIFunction(method);
    artSetJNIFunction(method, new_jni_func);
}

void hookRuntimeNativeLoad(JNIEnv *env, jobject jmethod) {
    jclass runtimeClass = env->FindClass("java/lang/Runtime");
    jmethodID nativeLoad = env->GetStaticMethodID(runtimeClass, "nativeLoad",
                                                  "(Ljava/lang/String;Ljava/lang/ClassLoader;Ljava/lang/String;)Ljava/lang/String;");
    env->ExceptionClear();
    if (g_api_level >= ANDROID_R) {
        nativeLoad = getArtMethod(env, jmethod);
    }
    if (!nativeLoad) {
        //for Android Q
        nativeLoad = env->GetStaticMethodID(runtimeClass, "nativeLoad",
                                            "(Ljava/lang/String;Ljava/lang/ClassLoader;Ljava/lang/Class;)Ljava/lang/String;");
        env->ExceptionClear();
    }
    if (!nativeLoad) {
        nativeLoad = env->GetStaticMethodID(runtimeClass, "nativeLoad",
                                            "(Ljava/lang/String;Ljava/lang/ClassLoader;)Ljava/lang/String;");
        env->ExceptionClear();
    }
    if (nativeLoad) {
        hookJNIMethod(nativeLoad, (void *) new_nativeLoad,
                      (void **) &patchEnv.orig_nativeLoad);
    } else {
        ALOGE("Error: cannot find nativeLoad method.");
    }
}

/**
 * Only called once.
 * @param javaMethod Method from Java
 * @param isArt Dalvik or Art
 * @param apiLevel Api level from Java
 */
void hookAndroidVM(JNIEnv *env, jobjectArray javaMethods, jstring appPackageName, jboolean isArt, jint apiLevel) {

    g_api_level = apiLevel;

    JNINativeMethod methods[] = {
            {"nativeMark", "()V", (void *) mark},
    };
    if (env->RegisterNatives(nativeEngineClass, methods, 1) < 0) {
        return;
    }

    patchEnv.app_packageName = (char *) env->GetStringUTFChars(appPackageName,
                                                               nullptr);

    patchEnv.api_level = apiLevel;
    patchEnv.method_getArtMethod = env->GetStaticMethodID(nativeEngineClass,
                                                          "getArtMethod",
                                                          "(Ljava/lang/reflect/Member;)J");

    measureNativeOffset(env, env->GetObjectArrayElement(javaMethods, NATIVE_MES), isArt);
    hookRuntimeNativeLoad(env, env->GetObjectArrayElement(javaMethods, NATIVE_LOAD));
}
