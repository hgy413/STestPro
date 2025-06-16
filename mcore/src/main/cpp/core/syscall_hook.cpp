//
// VirtualApp Native Project
//
#include "sk_jni.h"
#include <unistd.h>
#include <cstdlib>
#include <sys/ptrace.h>
#include <substrate/CydiaSubstrate.h>
#include <sys/stat.h>
#include <syscall.h>
#include <climits>
#include <sys/socket.h>
#include <sys/wait.h>
#include <sys/user.h>
#include <pthread.h>
#include <vector>
#include <cassert>

#include "syscall_hook.h"
#include "log.h"
#include "java_hook.h"

static inline void
hook_function(void *handle, const char *symbol, void *new_func, void **old_func) {
    void *addr = dlsym(handle, symbol);
    if (addr == nullptr) {
        ALOGE("Not found symbol : %s", symbol);
        return;
    }
    MSHookFunctionEx(addr, new_func, old_func);
}
