#include "mystack.h"
#include "xunwind.h"
#include <string>
#include <Substrate/SubstrateHook.h>
#include <set>
#include <vector>
#include <sys/stat.h>
#include <unistd.h>
#include <dlfcn.h>
#include <syscall.h>
#include <dirent.h>
#include <asm/mman.h>
#include <sys/mman.h>
#include <jni.h>
#include <unwind.h>
#include <android/log.h>
#include <core/log.h>
#include <cxxabi.h>

std::vector<_Unwind_Word> stack;
namespace {
    struct BacktraceState {
        void **current;
        void **end;
    };

    static _Unwind_Reason_Code unwindCallback(struct _Unwind_Context *context, void *arg) {
        BacktraceState *state = static_cast<BacktraceState *>(arg);
        uintptr_t pc = _Unwind_GetIP(context);
        stack.push_back(pc);
        if (pc) {
            if (state->current == state->end) {
                return _URC_END_OF_STACK;
            } else {
                *state->current++ = reinterpret_cast<void *>(pc);
            }
        }
        return _URC_NO_REASON;
    }
}

//static _Unwind_Reason_Code unwindCallback(struct _Unwind_Context* context, void* arg)
//{
//    std::vector<_Unwind_Word> &stack = *(std::vector<_Unwind_Word>*)arg;
//    stack.push_back(_Unwind_GetIP(context));
//    return _URC_NO_REASON;
//}


void callstackDump(int prio, const char *tag, void **buffer, size_t max) {
    stack.clear();
    BacktraceState state = {buffer, buffer + max};
    _Unwind_Backtrace(unwindCallback, &state);

    __android_log_print(prio, tag, "%s", "backtrace:\n");

    char buff[256];
    for (size_t i = 0; i < stack.size(); i++) {
        Dl_info info;
        if (!dladdr((void*)stack[i], &info)) {
            continue;
        }
        int addr = (char*)stack[i] - (char*)info.dli_fbase - 1;
        if (info.dli_sname == NULL || strlen(info.dli_sname) == 0) {
            sprintf(buff, "#%02d pc %08x  %s\n", i, addr, info.dli_fname);
        } else {
            sprintf(buff, "#%02d pc %08x  %s (%s+00)\n", i, addr, info.dli_fname, info.dli_sname);
        }
        __android_log_print(prio, tag, "%s", buff);
    }
}

void callstackLogcat(int prio, const char* tag) {
    const size_t max = 30; // 调用的层数
    void *buffer[max];
    callstackDump(prio, tag, buffer, max);
}

int g_EmptySignalPrio = ANDROID_LOG_ERROR;
std::string g_EmptySignalTag = "MyTest";
void handleEmptySignal(int signo) {
    RLOGE("handleEmptySignal:%d", signo);
    callstackLogcat(g_EmptySignalPrio, g_EmptySignalTag.c_str());
    // 恢复默认的信号处理器并重新触发信号
    signal(signo, SIG_DFL);
    raise(signo);
}

void captureEmptySignal(int prio, const char* tag) {
    g_EmptySignalPrio = prio;
    g_EmptySignalTag = tag;
    // 在root的pixel3xl中可以看到8球的崩溃栈，
    // 在 8球中，如果 signal(SIGSEGV，那就拦截不到 SIGTRAP
    //signal(SIGTRAP, handleEmptySignal);
    signal(SIGSEGV, handleEmptySignal);
}

//-----------------------------------------------
void print_backtrace(ucontext_t *uc) {
    Dl_info info;
    void **bp;
    void *ip;
#if defined(__aarch64__) || defined(__x86_64__)
    // 64位
    bp = (void **)uc->uc_mcontext.regs[29];  // x29 is the frame pointer
    ip = (void *)uc->uc_mcontext.pc;          // pc is the program counter
#else
    // 32位
#if defined(__arm__)
    bp = (void **)uc->uc_mcontext.arm_fp;     // ARM frame pointer
    ip = (void *)uc->uc_mcontext.arm_pc;      // ARM program counter
#elif defined(__i386__)
    bp = (void **)uc->uc_mcontext.gregs[REG_EBP]; // x86 frame pointer
    ip = (void *)uc->uc_mcontext.gregs[REG_EIP];  // x86 program counter
#else
#error "Unsupported architecture"
#endif
#endif

    __android_log_print(g_EmptySignalPrio, g_EmptySignalTag.c_str(), "Backtrace:");
    for (int i = 0; i < 30; i++) {
        if (ip == NULL) {
            break;
        }
        if (dladdr(ip, &info) && info.dli_fname) {
            const char *symname = info.dli_sname ? info.dli_sname : "unknown";
            int status;
            char *demangled = abi::__cxa_demangle(symname, nullptr, nullptr, &status);
            const char *final_symname = (status == 0 && demangled) ? demangled : symname;
            intptr_t offset = (char*)ip - (char*)info.dli_fbase;
            __android_log_print(g_EmptySignalPrio, g_EmptySignalTag.c_str(), "  #%02d  pc %p (offset %08lx)  %s (%s)", i, ip, offset, info.dli_fname, final_symname);
            if (demangled) {
                free(demangled);
            }
        } else {
            RLOGE("  #%02d  pc %p  <unknown>", i, ip);
        }
        if (bp == NULL) {
            break;
        }
        ip = bp[1];
        bp = (void **)bp[0];
    }
}


void signal_handler(int signum, siginfo_t *info, void *context) {
    ucontext_t *uc = (ucontext_t *)context;
    __android_log_print(g_EmptySignalPrio, g_EmptySignalTag.c_str(), "Received signal %d", signum);
    print_backtrace(uc);

    // 恢复默认的信号处理器并重新触发信号
    signal(signum, SIG_DFL);
    raise(signum);
}

void captureEmptySignal2(int prio, const char* tag) {
    g_EmptySignalPrio = prio;
    g_EmptySignalTag = tag;

    struct sigaction sa;
    sa.sa_flags = SA_SIGINFO;
    sa.sa_sigaction = signal_handler;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGSEGV, &sa, NULL);
    sigaction(SIGABRT, &sa, NULL);
}

//-----------------------------------------------
void logJavaStackTrace(JNIEnv *env, const char *logtag, android_LogPriority priority) {
    //  Throwable throwable = new Throwable();
    jclass throwableClass = env->FindClass("java/lang/Throwable");
    jmethodID constructor = env->GetMethodID(throwableClass, "<init>", "()V");
    jobject throwableInstance = env->NewObject(throwableClass, constructor);

    // StackTraceElement[] stackTraceElements = throwable.getStackTrace();
    jmethodID getStackTrace = env->GetMethodID(throwableClass, "getStackTrace", "()[Ljava/lang/StackTraceElement;");
    jobjectArray stackTraceElements = (jobjectArray) env->CallObjectMethod(throwableInstance, getStackTrace);
    jsize stackTraceLength = env->GetArrayLength(stackTraceElements);

    jclass stackTraceElementClass = env->FindClass("java/lang/StackTraceElement");
    jmethodID toStringMethod = env->GetMethodID(stackTraceElementClass, "toString", "()Ljava/lang/String;");

    // for (StackTraceElement element : stackTraceElements) {
    for (jsize i = 0; i < stackTraceLength; i++) {
        jobject stackTraceElement = env->GetObjectArrayElement(stackTraceElements, i);
        jstring stackTraceElementString = (jstring) env->CallObjectMethod(stackTraceElement, toStringMethod);
        const char *stackTraceElementChars = env->GetStringUTFChars(stackTraceElementString, NULL);
        __android_log_print(priority, logtag, "%s", stackTraceElementChars);
        env->ReleaseStringUTFChars(stackTraceElementString, stackTraceElementChars);
        env->DeleteLocalRef(stackTraceElement);
        env->DeleteLocalRef(stackTraceElementString);
    }

    // 清理局部引用
    env->DeleteLocalRef(stackTraceElements);
    env->DeleteLocalRef(stackTraceElementClass);
    env->DeleteLocalRef(throwableInstance);
    env->DeleteLocalRef(throwableClass);
}

void logLocalCurrentThread(const char *logtag, android_LogPriority priority, const char *prefix) {
    // xunwind_cfi_log(XUNWIND_CURRENT_PROCESS, XUNWIND_CURRENT_THREAD, NULL, TAG, ANDROID_LOG_ERROR, NULL);
    xunwind_cfi_log(XUNWIND_CURRENT_PROCESS, XUNWIND_CURRENT_THREAD, NULL, logtag, priority, prefix);
}

void logLocalAllThread(const char *logtag, android_LogPriority priority, const char *prefix) {
    // xunwind_cfi_log(XUNWIND_CURRENT_PROCESS, XUNWIND_ALL_THREADS, NULL, TAG, ANDROID_LOG_ERROR, NULL);
    xunwind_cfi_log(XUNWIND_CURRENT_PROCESS, XUNWIND_ALL_THREADS, NULL, logtag, priority, prefix);
}