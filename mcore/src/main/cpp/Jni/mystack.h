#ifndef EBALLAIMASSIST_MYSTACK_H
#define EBALLAIMASSIST_MYSTACK_H

#include <android/log.h>
#include <jni.h>

// callstackLogcat(ANDROID_LOG_ERROR, TAG);
void callstackLogcat(int prio, const char* tag);
void captureEmptySignal(int prio, const char* tag);// 要在游戏启动后调用，比如 jni_nativeLaunchEngine

/*
测试发现 captureEmptySignal有时抓不到崩溃，使用captureEmptySignal2会更好，通过主动制造崩溃来打日志，比如：
#include "syscall_hook.h"
HOOK_DEF(int, stat, const char *pathname, struct stat *statbuf) {
    if (pathname && strstr(pathname, "main_progression") && strstr(pathname, ".json")) {
        RLOGE("stat called with: %s", pathname);
        // 模拟一个非法访问，触发 SIGSEGV 信号
        volatile int *p = (int *)0;
        *p = 0;
    }
    return o

captureEmptySignal2(ANDROID_LOG_ERROR, TAG);// 捕获空指针异常
void *handle = dlopen("libc.so", RTLD_NOW);
HOOK_SYMBOL(handle, stat);
 * */

void captureEmptySignal2(int prio, const char* tag);


/*
 *   logLocalCurrentThread(TAG, ANDROID_LOG_WARN, nullptr);
 *   logJavaStackTrace(env, TAG, ANDROID_LOG_INFO);
 * */
void logJavaStackTrace(JNIEnv *env, const char *logtag, android_LogPriority priority);

// xwnd
void logLocalCurrentThread(const char *logtag, android_LogPriority priority, const char *prefix);

void logLocalAllThread(const char *logtag, android_LogPriority priority, const char *prefix);

#endif