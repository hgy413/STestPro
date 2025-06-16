#ifndef __SUBSTRATEHOOK_H__
#define __SUBSTRATEHOOK_H__


#include <stdlib.h>

#define _extern extern "C" __attribute__((__visibility__("default")))

#ifdef __cplusplus
extern "C" {
#endif

// 新接口，返回void*类型的hook句柄
void* MSHookFunctionEx(void *symbol, void *replace, void **result);

// 新接口，接受hook句柄作为参数
int MSUnhookFunctionEx(void *hook_token);

#ifdef __cplusplus
}
#endif

#endif
