//
// VirtualApp Native Project
//

#ifndef NDK_CORE_H
#define NDK_CORE_H

#include <jni.h>
#include <stdlib.h>


#include "jni_helper.h"
#include "core/syscall_hook.h"
#include "core/java_hook.h"

#define JNI_CLASS_NAME "com/aimline/pro/client/ProNEngine"
#define REFLECT_CLASS_NAME "com/google/android/gms/signin/internal/zzz"
extern std::string g_hostPkgName;
extern jclass nativeEngineClass;
extern jclass reflectClass;
extern JavaVM * vm;

JNIEnv *getEnv();

JNIEnv *ensureEnvCreated();


JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM *vm, void *reserved);
JNIEXPORT void JNICALL JNI_OnUnload(JavaVM* vm, void* reserved);


#endif //NDK_CORE_H
