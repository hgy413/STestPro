#include "chetoDebugAds.h"
#include "chetoCalc.h"
#include "chetoDebug.h"
#include "chetoGameFunc.h"
#include "mystack.h"

HOOK_DEF(u_long,  interstitials, u_long adsMananger_v, char** a2) {
    RLOGE("interstitials:adsMananger_v:%08x, a2:%s", adsMananger_v, *a2);
    //callstackLogcat(ANDROID_LOG_WARN, TAG);
    u_long ret = orig_interstitials(adsMananger_v, a2);
    // v14就是ret，打印函数偏移和调用结果
    if (ret != 0) {
        // 获取虚函数表指针
        u_long vtable = *((u_long*)ret);
        // 计算偏移0x30处的函数地址
        u_long func_addr = *((u_long*)(vtable + 0x30));
        // 计算相对于so基地址的偏移
        u_long func_offset = func_addr - cheto->mCGF->mCGD->sobase;

        RLOGE("interstitials: vtable+0x30 func_offset:%08x, func_addr:%08x", func_offset, func_addr);


        // 正确的函数指针转换和调用
        typedef int (*VTableFunc)(int, int);
        VTableFunc func = (VTableFunc)func_addr;
        int result = func(ret, 1);

        RLOGE("interstitials: vtable+0x30 function call result: %d", result);
        RLOGE("interstitials: condition (!result): %s", !result ? "true" : "false");
    }

    return ret;
}

HOOK_DEF(bool, isPayingCustomer, u_long userInfo_v, char** a2) {
    bool ret = orig_isPayingCustomer(userInfo_v, a2);
    u_long my_userInfo_v = cheto->mCGF->userInfo();
    RLOGE("isPayingCustomer:userInfo_v:%08x[%08x], a2:%s, ret:%d", userInfo_v, my_userInfo_v, *a2, ret);
    return ret; // 返回true，表示所有用户都是付费用户，可以去掉广告
}

HOOK_DEF(int, localSessionCount, u_long userInfo_v, char** a2) {
    int ret = orig_localSessionCount(userInfo_v, a2);
    RLOGE("localSessionCount:userInfo_v:%08x, a2:%s, ret:%d", userInfo_v, *a2, ret);
    return ret;// 返回1，表示本地运行次数为1，可以去掉广告
}

chetoDebugAds::chetoDebugAds(chetoDebug *debug) {
    mDebug = debug;
    mCALC = debug->mCALC;
    mCGF = mCALC->mCGF;
}

u_long interstitials_off = 0;
u_long isPayingCustomer_off = 0;
u_long localSessionCount_off = 0;
void chetoDebugAds::hook() const {
    if (strstr(mCALC->mCGF->mCGD->soname.c_str(), "-961.so")) {
        //36.4.1
        interstitials_off = 0xfd7628;
        isPayingCustomer_off = 0xfb083c;
        localSessionCount_off = 0xFB1034;
    }

    // hook
    u_long sobase = mCALC->mCGF->mCGD->sobase;
    if (interstitials_off) {
        shadowhook_hook_func_addr((void *) (sobase + interstitials_off),
                       (void *) new_interstitials,
                       (void **) &orig_interstitials);
    }

    if (isPayingCustomer_off) {
        shadowhook_hook_func_addr((void *) (sobase + isPayingCustomer_off),
                       (void *) new_isPayingCustomer,
                       (void **) &orig_isPayingCustomer);
    }

    if (localSessionCount_off) {
        shadowhook_hook_func_addr((void *) (sobase + localSessionCount_off),
                       (void *) new_localSessionCount,
                       (void **) &orig_localSessionCount);
    }
} 