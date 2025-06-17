#include "chetoDebug.h"
#include "chetoCalc.h"


chetoDebug::chetoDebug(chetoCalc *calc) {
    mCALC = calc;

}

chetoDebug::~chetoDebug() {

}

std::set<u_long> logOnceSet;
HOOK_DEF(u_long, getClassFunc, u_long param, u_long funOffset) {
    u_long funAddr = orig_getClassFunc(param, funOffset);
    std::string strFunName = (char *) (*(u_long *) funOffset);
    u_long realAddr = funAddr - cheto->mCGF->mCGD->sobase;
    if (logOnceSet.find(realAddr) == logOnceSet.end()) {
        logOnceSet.insert(realAddr);
        RLOGE("getClassFunc:param:%08x, funOffset:%s, (IDA)funAddr:%p", param, strFunName.c_str(), realAddr);
    }
    return funAddr;
}

u_long getClassFunc_off = 0;
void chetoDebug::initHookSys() {
    if (strstr(mCALC->mCGF->mCGD->soname.c_str(), "-949.so")) {
        //36.3.4
        getClassFunc_off = 0x11A6808;// SubstrateHook只能hook内部函数0x11A6864
    }
}

void chetoDebug::hookSys() {
    if (!mIsEnableDebug && mIsInitHook) {
        return;
    }
    mIsInitHook = true;
    if (shadowhook_get_init_errno() != SHADOWHOOK_ERRNO_OK) {
        shadowhook_init(SHADOWHOOK_MODE_UNIQUE, false);
    }

    initHookSys();
    u_long sobase = mCALC->mCGF->mCGD->sobase;
    if (getClassFunc_off) {
        shadowhook_hook_func_addr((void *) (sobase + getClassFunc_off),
                       (void *) new_getClassFunc,
                       (void **) &orig_getClassFunc);
    }

}