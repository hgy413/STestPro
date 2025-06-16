//
// VirtualApp Native Project
//
#pragma once

#include <android/log.h>

#define LOGOPEN 0
#define TAG "STest_Lib"

#if LOGOPEN == 1
#define ALOGI(...) __android_log_print(ANDROID_LOG_INFO, TAG ,__VA_ARGS__)
#define ALOGD(...) __android_log_print(ANDROID_LOG_DEBUG, TAG ,__VA_ARGS__)
#define ALOGW(...) __android_log_print(ANDROID_LOG_WARN, TAG ,__VA_ARGS__)
#define ALOGE(...) __android_log_print(ANDROID_LOG_ERROR, TAG ,__VA_ARGS__)
#else
#define ALOGI(...) NULL
#define ALOGD(...) NULL
#define ALOGW(...) NULL
#define ALOGE(...) NULL
#endif

// printMemory(pThis->loader_sobase, 0x68DC94, 0x68DFA8 - 0x68DC94);
void printMemory(unsigned long base, unsigned long offset, int length);

// 总是显示
#define LOGE(...) NULL//__android_log_print(ANDROID_LOG_ERROR, TAG ,__VA_ARGS__)

#define RLOGE(...) __android_log_print(ANDROID_LOG_ERROR, TAG ,__VA_ARGS__)
