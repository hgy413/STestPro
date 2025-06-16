//
// VirtualApp Native Project
//
#include <core/syscall_hook.h>
#include <core/log.h>
#include <sys/ptrace.h>
#include <unistd.h>
#include <future>
#include <aes/crypt.h>
#include <JniHook/JniHook.h>
#include "jni.h"
#include "patchUtils.h"

void detachCurrentThread() {
    vm->DetachCurrentThread();
}

std::string g_hostPkgName;
std::string g_appPkgName;
std::string g_hostApkPath;

static size_t methodSize;
size_t calculateMethodSize(JNIEnv *env) {
    ALOGE("calculateMethodSize start");
    jclass clz = env->FindClass("oO0OO0oo/oO000o0o");
    jmethodID jmethodId1 = env->GetStaticMethodID(clz, "oO000o0o", "()V");
    jmethodID jmethodId2 = env->GetStaticMethodID(clz, "ooOOOOOo", "()V");
    void *nativeOffset =  JniHook::GetMethod(env, clz, jmethodId1);
    void *nativeOffset2 =  JniHook::GetMethod(env, clz, jmethodId2);
    methodSize = (size_t) nativeOffset2 - (size_t) nativeOffset;

    ALOGE("calculateMethodSize %d", methodSize);
    return methodSize;
}

static void jni_nativeLaunchEngine(JNIEnv *env, jclass clazz, jstring hostApkPath, jobjectArray javaMethods,
                                   jobject context, jstring hostPackageName, jstring appPackageName,
                                   jboolean isGmsInstalled, jboolean isArt, jint apiLevel, jstring patchData) {

    g_hostApkPath = env->GetStringUTFChars(hostApkPath,NULL);
    g_hostPkgName = env->GetStringUTFChars(hostPackageName,NULL);
    g_appPkgName = env->GetStringUTFChars(appPackageName,NULL);
    if (!g_hostPkgName.empty()) {
        ALOGE("g_hostPkgName:%s", g_hostPkgName.c_str());
    }
    if (!g_appPkgName.empty()) {
        LOGE("g_appPkgName2:%s", g_appPkgName.c_str());
        if (std::string::npos != g_appPkgName.find("eightballpool")) {
            patchUtils::parseData(patchData);// 仅在8球时做patch
        }
    }
//    JniHook::InitJniHook(env, apiLevel);
//    calculateMethodSize(env);
// 打开 hookAndroidVM 可以监听so加载，已确认可行，只是暂时没必要
    hookAndroidVM(env, javaMethods, hostPackageName, appPackageName, isArt, apiLevel);
}


static void
jni_nativeEnableIORedirect(JNIEnv *env, jclass, jstring soPath, jstring soPath64,
                           jstring nativePath, jint apiLevel, jstring packageName,
                           jstring hostPackageName) {
    ScopeUtfString so_path(soPath);
    ScopeUtfString so_path_64(soPath64);
    ScopeUtfString native_path(nativePath);
    ScopeUtfString package_name(packageName);
    ScopeUtfString host_package_name(hostPackageName);
    IOHook::start(env, so_path.c_str(), so_path_64.c_str(), native_path.c_str(),
                  apiLevel, package_name.c_str(), host_package_name.c_str());
}

static void jni_nativeIOWhitelist(JNIEnv *env, jclass jclazz, jstring _path) {
    ScopeUtfString path(_path);
    IOHook::whitelist(path.c_str());
}

static void jni_nativeIOForbid(JNIEnv *env, jclass jclazz, jstring _path) {
    ScopeUtfString path(_path);
    IOHook::forbid(path.c_str());
}

static void jni_nativeIOReadOnly(JNIEnv *env, jclass jclazz, jstring _path) {
    ScopeUtfString path(_path);
    IOHook::readOnly(path.c_str());
}


static void jni_nativeIORedirect(JNIEnv *env, jclass jclazz, jstring origPath, jstring newPath) {
    ScopeUtfString orig_path(origPath);
    ScopeUtfString new_path(newPath);
    IOHook::relocate(orig_path.c_str(), new_path.c_str());

}

static jstring jni_nativeGetRedirectedPath(JNIEnv *env, jclass jclazz, jstring origPath) {
    ScopeUtfString orig_path(origPath);
    char buffer[PATH_MAX];
    const char *redirected_path = IOHook::query(orig_path.c_str(), buffer, sizeof(buffer));
    if (redirected_path != nullptr) {
        return env->NewStringUTF(redirected_path);
    }
    return nullptr;
}

static jstring jni_nativeReverseRedirectedPath(JNIEnv *env, jclass jclazz, jstring redirectedPath) {
    ScopeUtfString redirected_path(redirectedPath);
    char buffer[PATH_MAX];
    const char *orig_path = IOHook::reverse(redirected_path.c_str(), buffer, sizeof(buffer));
    return env->NewStringUTF(orig_path);
}

/////////////// GET DECLARED METHOD ///////////////
static jobject getDeclaredMethod_internal(
        jobject clazz,
        jstring method_name,
        jobjectArray params) {
    JNIEnv *env = ensureEnvCreated();
    jclass clazz_class = env->GetObjectClass(clazz);
    jmethodID get_declared_method_id = env->GetMethodID(clazz_class, "getDeclaredMethod",
                                                        "(Ljava/lang/String;[Ljava/lang/Class;)Ljava/lang/reflect/Method;");

    jobject res = env->CallObjectMethod(clazz, get_declared_method_id,
                                        method_name, params);
    if (env->ExceptionCheck()) {
        env->ExceptionDescribe();
        env->ExceptionClear();
    }
    jobject global_res = nullptr;
    if (res != nullptr) {
        global_res = env->NewGlobalRef(res);
    }
    detachCurrentThread();
    return global_res;
}

static jobject jni_getDeclaredMethod(
        JNIEnv *env,
        jclass interface,
        jobject clazz,
        jstring method_name,
        jobjectArray params) {
    auto global_clazz = env->NewGlobalRef(clazz);
    jstring global_method_name = (jstring) env->NewGlobalRef(method_name);
    int arg_length = env->GetArrayLength(params);
    jobjectArray global_params = nullptr;
    if (params != nullptr) {
        for (int i = 0; i < arg_length; i++) {
            jobject element = (jobject) env->GetObjectArrayElement(params, i);
            jobject global_element = env->NewGlobalRef(element);
            env->SetObjectArrayElement(params, i, global_element);
        }
        global_params = (jobjectArray) env->NewGlobalRef(params);
    }

    auto future = std::async(&getDeclaredMethod_internal, global_clazz,
                             global_method_name,
                             global_params);
    auto result = future.get();
    if (env->ExceptionCheck()) {
        env->ExceptionDescribe();
        env->ExceptionClear();
    }
    return result;
}

/////////////// GET METHOD ///////////////
static jobject getMethod_internal(
        jobject clazz,
        jstring method_name,
        jobjectArray params) {
    JNIEnv *env = ensureEnvCreated();
    jclass clazz_class = env->GetObjectClass(clazz);
    jmethodID get_declared_method_id = env->GetMethodID(clazz_class, "getMethod",
                                                        "(Ljava/lang/String;[Ljava/lang/Class;)Ljava/lang/reflect/Method;");
    jobject res = env->CallObjectMethod(clazz, get_declared_method_id,
                                        method_name, params);
    if (env->ExceptionCheck()) {
        env->ExceptionDescribe();
        env->ExceptionClear();
    }
    jobject global_res = nullptr;
    if (res != nullptr) {
        global_res = env->NewGlobalRef(res);
    }

    detachCurrentThread();
    return global_res;
}

static jobject jni_getMethod(
        JNIEnv *env,
        jclass interface,
        jobject clazz,
        jstring method_name,
        jobjectArray params) {
    auto global_clazz = env->NewGlobalRef(clazz);
    jstring global_method_name = (jstring) env->NewGlobalRef(method_name);
    int arg_length = env->GetArrayLength(params);
    jobjectArray global_params = nullptr;
    if (params != nullptr) {
        for (int i = 0; i < arg_length; i++) {
            jobject element = (jobject) env->GetObjectArrayElement(params, i);
            jobject global_element = env->NewGlobalRef(element);
            env->SetObjectArrayElement(params, i, global_element);
        }
        global_params = (jobjectArray) env->NewGlobalRef(params);
    }
    auto future = std::async(&getMethod_internal, global_clazz,
                             global_method_name,
                             global_params);
    auto result = future.get();
    if (env->ExceptionCheck()) {
        env->ExceptionDescribe();
        env->ExceptionClear();
    }
    return result;
}

/////////////// GET DECLARED FIELD ///////////////
static jobject getDeclaredField_internal(
        jobject object,
        jstring field_name) {
    JNIEnv *env = ensureEnvCreated();
    jclass clazz_class = env->GetObjectClass(object);
    jmethodID methodId = env->GetMethodID(clazz_class, "getDeclaredField",
                                          "(Ljava/lang/String;)Ljava/lang/reflect/Field;");
    jobject res = env->CallObjectMethod(object, methodId, field_name);
    if (env->ExceptionCheck()) {
        env->ExceptionDescribe();
        env->ExceptionClear();
    }
    jobject global_res = nullptr;
    if (res != nullptr) {
        global_res = env->NewGlobalRef(res);
    }

    detachCurrentThread();
    return global_res;
}

static jobject jni_getDeclaredField(
        JNIEnv *env,
        jclass interface,
        jobject object,
        jstring field_name) {
    auto global_object = env->NewGlobalRef(object);
    jstring global_field_name = (jstring) env->NewGlobalRef(field_name);
    auto future = std::async(&getDeclaredField_internal, global_object,
                             global_field_name);
    auto result = future.get();
    if (env->ExceptionCheck()) {
        env->ExceptionDescribe();
        env->ExceptionClear();
    }
    return result;
}


static void jni_nativeReplaceMethod(JNIEnv *env, jclass clazz, jobject src, jobject dest) {
    void *nativeOffset = JniHook::GetMethod(env, src);
    void *nativeOffset2 = JniHook::GetMethod(env, dest);
    memcpy(nativeOffset, nativeOffset2, methodSize);
}

HOOK_JNI(jobject, newInstance0, JNIEnv* env, jobject javaMethod, jobjectArray javaArgs) {
    jobject result = orig_newInstance0(env, javaMethod, javaArgs);
    jthrowable exc = env->ExceptionOccurred();
    if (exc) {
        env->ExceptionClear();
    }
    env = ensureEnvCreated();
    env->CallStaticVoidMethod(nativeEngineClass, patchEnv.method_constructorNewInstance0, result);
    if (env->ExceptionOccurred()) {
        env->ExceptionClear();
    }
    return result;
}

static void jni_nativeHookConstructorNewInstance(JNIEnv *env, jclass clazz, jobject method) {
    patchEnv.method_constructorNewInstance0 = env->GetStaticMethodID(nativeEngineClass,
                                                                     "getDeclaredMethod2", // onConstructorNewInstance0
                                                                     "(Ljava/lang/Object;)V");
    const char* className = "java/lang/reflect/Constructor";
    JniHook::HookJniFun(env, className, "newInstance0", "([Ljava/lang/Object;)Ljava/lang/Object;",
                        (void *) new_newInstance0,
                        (void **) (&orig_newInstance0), false);
}

jclass nativeEngineClass;
JavaVM *vm;

void anti_debug() {
    ptrace(PTRACE_TRACEME, 0, 0, 0);
}

JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM *_vm, void *reserved) {
    vm = _vm;
    JNIEnv *env;
    _vm->GetEnv(reinterpret_cast<void **>(&env), JNI_VERSION_1_6);
    nativeEngineClass = (jclass) env->NewGlobalRef(env->FindClass(JNI_CLASS_NAME));
    static JNINativeMethod methods[] = {
            {"nativeLaunchEngine",          "(Ljava/lang/String;[Ljava/lang/Object;Landroid/content/Context;Ljava/lang/String;Ljava/lang/String;ZZILjava/lang/String;)V",       (void *) jni_nativeLaunchEngine},
//            {"nativeReverseRedirectedPath", "(Ljava/lang/String;)Ljava/lang/String;",                                                         (void *) jni_nativeReverseRedirectedPath},
//            {"nativeGetRedirectedPath",     "(Ljava/lang/String;)Ljava/lang/String;",                                                         (void *) jni_nativeGetRedirectedPath},
//            {"nativeIORedirect",            "(Ljava/lang/String;Ljava/lang/String;)V",                                                        (void *) jni_nativeIORedirect},
//            {"nativeIOWhitelist",           "(Ljava/lang/String;)V",                                                                          (void *) jni_nativeIOWhitelist},
//            {"nativeIOForbid",              "(Ljava/lang/String;)V",                                                                          (void *) jni_nativeIOForbid},
//            {"nativeIOReadOnly",            "(Ljava/lang/String;)V",                                                                          (void *) jni_nativeIOReadOnly},
//            {"nativeEnableIORedirect",      "(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;ILjava/lang/String;Ljava/lang/String;)V", (void *) jni_nativeEnableIORedirect},
            {"nativeGetDeclaredMethod",                "(Ljava/lang/Object;Ljava/lang/String;[Ljava/lang/Class;)Ljava/lang/reflect/Method;", (void *) jni_getDeclaredMethod},
            {"nativeGetMethod",                        "(Ljava/lang/Object;Ljava/lang/String;[Ljava/lang/Class;)Ljava/lang/reflect/Method;", (void *) jni_getMethod},
            {"nativeGetDeclaredField",                 "(Ljava/lang/Object;Ljava/lang/String;)Ljava/lang/reflect/Field;",                    (void *) jni_getDeclaredField},
            {"nativeGetMethod2",                 "(Ljava/lang/reflect/Method;Ljava/lang/reflect/Method;)V",                               (void *) jni_nativeReplaceMethod},
            {"nativeGetDeclaredMethod2",    "(Ljava/lang/Object;)V",                                                                 (void *) jni_nativeHookConstructorNewInstance}
    };
    if (env->RegisterNatives(nativeEngineClass, methods, sizeof(methods) / sizeof(methods[0])) <
        0) {
        return JNI_ERR;
    }
    anti_debug();
//    LOGE("enable sandhook");
//    Sandhook_JNI_OnLoad(vm, env);
    return JNI_VERSION_1_6;
}

JNIEnv *getEnv() {
    JNIEnv *env;
    vm->GetEnv(reinterpret_cast<void **>(&env), JNI_VERSION_1_6);
    return env;
}

JNIEnv *ensureEnvCreated() {
    JNIEnv *env = getEnv();
    if (env == nullptr) {
        vm->AttachCurrentThread(&env, nullptr);
    }
    return env;
}

extern "C" __attribute__((constructor)) void _init(void) {
//    IOHook::init_env_before_all();
}