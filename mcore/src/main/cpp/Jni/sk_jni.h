#pragma once
#include <jni.h>
#include <unistd.h>
#include <future>
#include <dlfcn.h>
#include <cstddef>
//
#include <sys/ptrace.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <set>
#include <string>

#include "jni_helper.h"
#include "core/log.h"
#include "core/obfuscate.h"
#include "core/syscall_hook.h"
#include "core/java_hook.h"

#include "shadowhook.h"
#include "SubstrateHook.h"

class chetoCalc;
extern std::string g_hostPkgName;
extern chetoCalc* cheto;

extern jclass nativeEngineClass;
extern JavaVM * vm;

JNIEnv *getEnv();

JNIEnv *ensureEnvCreated();

JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM *vm, void *reserved);
JNIEXPORT void JNICALL JNI_OnUnload(JavaVM* vm, void* reserved);

