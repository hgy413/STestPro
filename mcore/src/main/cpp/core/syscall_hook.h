//
// VirtualApp Native Project
//

#pragma once


#include <string>
#include <map>
#include <list>
#include <jni.h>
#include <dlfcn.h>
#include <stddef.h>
#include <fcntl.h>
#include <dirent.h>
#include <sys/syscall.h>

#include "jni/jni_helper.h"

#define ANDROID_K 19
#define ANDROID_L 21
#define ANDROID_L2 22
#define ANDROID_M 23
#define ANDROID_N 24
#define ANDROID_N2 25
#define ANDROID_O 26
#define ANDROID_O2 27
#define ANDROID_P 28
#define ANDROID_Q 29
#define ANDROID_R 30

#define HOOK_SYMBOL(handle, func) hook_function(handle, #func, (void*) new_##func, (void**) &orig_##func)
#define HOOK_SYSCALL(syscall_name) \
case __NR_##syscall_name: \
MSHookFunction(func, (void *) new_##syscall_name, (void **) &orig_##syscall_name); \
pass++; \
break;

#define HOOK_SYSCALL_(syscall_name) \
case __NR_##syscall_name: \
MSHookFunction(func, (void *) new___##syscall_name, (void **) &orig___##syscall_name); \
pass++; \
break;

#define HOOK_DEF(ret, func, ...) \
  ret (*orig_##func)(__VA_ARGS__); \
  ret new_##func(__VA_ARGS__)

#define CHECK_NE(a, b) \
  if ((a) == (b)) abort();


#if defined(__arm__)
#define CRASH() \
    do { \
        asm volatile ( \
            "mov r0, 0\n\t" \
            "mov sp, r0\n\t" \
            "mov lr, r0\n\t" \
            "mov pc, r0" \
            ::: "r0", "sp", "lr", "pc", "memory" \
        ); \
    } while (0)
#elif defined(__aarch64__)
#define CRASH() \
    do { \
        asm volatile ( \
            "mov x0, 0\n\t" \
            "mov x29, x0\n\t" \
            "mov sp, x0\n\t" \
            "mov lr, x0\n\t" \
            "br x0" \
            ::: "x0", "x29", "sp", "lr", "memory" \
        ); \
    } while (0)
#else
// 根据需求选择：
    // 1. 抛出编译错误
    //#error "不支持的架构"
    // 2. 提供替代崩溃实现
    #define CRASH() \
        do { \
            *(volatile int *)0 = 0;  // 写入NULL指针引发崩溃
        } while (0)
#endif


namespace IOHook {
}

