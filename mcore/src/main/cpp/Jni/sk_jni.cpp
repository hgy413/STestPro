#include "sk_jni.h"
#include "Aim.h"
#include "chetoCalc.h"
#include "mystack.h"

void detachCurrentThread() {
    vm->DetachCurrentThread();
}

std::string g_hostPkgName;
std::string g_appPkgName;
std::string g_hostApkPath;
std::string g_pluginNativeLibraryDir;
chetoCalc* cheto = nullptr;

static void jni_nativeLaunchEngine(JNIEnv *env, jclass clazz, jstring hostApkPath, jobjectArray javaMethods,
                                   jobject context, jstring hostPackageName, jstring appPackageName,
                                   jboolean isGmsInstalled, jboolean isArt, jboolean isMainApp, jboolean isHideAll, jboolean isLocalFragment, jint apiLevel,
                                   jstring pluginNativeLibraryDir, jstring patchData, jint gameVersion) {

    g_hostApkPath = env->GetStringUTFChars(hostApkPath,NULL);
    g_hostPkgName = env->GetStringUTFChars(hostPackageName,NULL);
    g_appPkgName = env->GetStringUTFChars(appPackageName,NULL);
    g_pluginNativeLibraryDir = env->GetStringUTFChars(pluginNativeLibraryDir,NULL);

    captureEmptySignal(ANDROID_LOG_ERROR, TAG);// 捕获空指针异常



// 打开 hookAndroidVM 可以监听so加载，已确认可行，只是暂时没必要
    hookAndroidVM(env, javaMethods, appPackageName, isArt, apiLevel);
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


jclass nativeEngineClass;
JavaVM *vm;
JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM *_vm, void *reserved) {
    vm = _vm;
    JNIEnv *env;
    _vm->GetEnv(reinterpret_cast<void **>(&env), JNI_VERSION_1_6);
    nativeEngineClass = (jclass) env->NewGlobalRef(env->FindClass(AY_OBFUSCATE("com/aimline/pro/client/ProNEngine")));
    static JNINativeMethod methods[] = {
            {AY_OBFUSCATE("nativeLaunchEngine"), AY_OBFUSCATE("(Ljava/lang/String;[Ljava/lang/Object;Landroid/content/Context;Ljava/lang/String;Ljava/lang/String;ZZZZZILjava/lang/String;Ljava/lang/String;I)V"),       (void *) jni_nativeLaunchEngine},
            {AY_OBFUSCATE("nativeGetDeclaredMethod"), AY_OBFUSCATE("(Ljava/lang/Object;Ljava/lang/String;[Ljava/lang/Class;)Ljava/lang/reflect/Method;"), (void *) jni_getDeclaredMethod},
            {AY_OBFUSCATE("nativeGetMethod"),         AY_OBFUSCATE("(Ljava/lang/Object;Ljava/lang/String;[Ljava/lang/Class;)Ljava/lang/reflect/Method;"), (void *) jni_getMethod},
            {AY_OBFUSCATE("nativeGetDeclaredField"),  AY_OBFUSCATE("(Ljava/lang/Object;Ljava/lang/String;)Ljava/lang/reflect/Field;"),                    (void *) jni_getDeclaredField},
    };
    if (env->RegisterNatives(nativeEngineClass, methods, sizeof(methods) / sizeof(methods[0])) <
        0) {
        return JNI_ERR;
    }
    return AimInit(env, reserved);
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