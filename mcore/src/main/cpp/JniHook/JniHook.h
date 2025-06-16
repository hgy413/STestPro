#ifndef VIRTUAL_APP_JNIHOOK_H
#define VIRTUAL_APP_JNIHOOK_H

#include "ArtMethod.h"
#include <jni.h>

#define HOOK_JNI(ret, func, ...) \
  ret (*orig_##func)(__VA_ARGS__); \
  ret new_##func(__VA_ARGS__)



/*
 *
测试示例：
HiddenApiBypass.addHiddenApiExemptions("Ljava/lang/reflect/Executable;");
HiddenApiBypass.addHiddenApiExemptions("Ljava/lang/reflect/Field;");
HOOK_JNI(jstring, abc, JNIEnv* env, jobject javaMethod, jstring jstr) {
    const char *c_result = env->GetStringUTFChars(jstr, nullptr);
    RLOGE("Hooked abc result: %s", c_result);
    env->ReleaseStringUTFChars(jstr, c_result);
    jstring result = orig_abc(env, javaMethod, jstr);
    return result;
}
const char* className = "com/aimline/pro/client/ProNEngine";
JniHook::HookJniFun(env, className, "abc", "(Ljava/lang/String;)Ljava/lang/String;", (void *) new_abc, (void **) (&orig_abc), true);
 *
 * */
class JniHook {
public:
    static void InitJniHook(JNIEnv *env, int api_level, jobject classLoader);
    static void InitUserClassLoader(jobject classLoader);
    static void HookJniFunEx(JNIEnv *env, const char *class_name, const char *method_name, const char *sign, void * new_fun, void ** orig_fun,
                           bool is_static, bool is_use_classLoader);
    static void HookJniFun(JNIEnv *env, const char *class_name, const char *method_name, const char *sign, void * new_fun, void ** orig_fun,
                           bool is_static);
    static void HookJniFun(JNIEnv *env, jobject java_method, void *new_fun, void **orig_fun, bool is_static);
    static void * GetMethod(JNIEnv *env, jobject method);
    static void * GetMethod(JNIEnv *env, jclass clazz, jmethodID methodId);
};

#endif //VIRTUAL_APP_JNIHOOK_H
