#include "chetoDebug.h"
#include "chetoCalc.h"


chetoDebug::chetoDebug(chetoCalc *calc) {
    mCALC = calc;

}

chetoDebug::~chetoDebug() {

}

// 对应calc_oneloop
HOOK_DEF(bool, process_visualsRequired, u_long table, double oneLoopTime, bool isSpin) {
    u_long table_v = cheto->mCGF->table();
    RLOGE("process_visualsRequired:table:%08x[%08x], oneLoopTime:%f, isSpin:%d", table, table_v, oneLoopTime, isSpin);
    bool ret = orig_process_visualsRequired(table, oneLoopTime, isSpin);
    //RLOGE("process_visualsRequired ret:%d", ret);
    return ret;// 返回true表示继续循环，返回false表示结束计算
}

std::set<u_long> logOnceSet;
HOOK_DEF(u_long, getClassFunc, u_long param, u_long funOffset) {
    u_long funAddr = orig_getClassFunc(param, funOffset);
    std::string strFunName = (char *) (*(u_long *) funOffset);
    u_long realAddr = funAddr - cheto->mCGF->mCGD->sobase;
//    if (logOnceSet.find(realAddr) == logOnceSet.end()) {
//        logOnceSet.insert(realAddr);
//        RLOGE("getClassFunc:param:%08x, funOffset:%s, (IDA)funAddr:%p", param, strFunName.c_str(), realAddr);
//    }
    if (logOnceSet.find(realAddr) == logOnceSet.end()) {
        u_long gameManager_v = cheto->mCGF->gameManager();
        u_long table_v = cheto->mCGF->table();
        bool isInsert = true;
        if (gameManager_v != 0 && param == gameManager_v) {
           // RLOGE("getClassFunc:param:%08x[gameManager_v], funOffset:%s, (IDA)funAddr:%p", param, strFunName.c_str(), realAddr);
        } else if (table_v != 0 && param == table_v) {
            RLOGE("getClassFunc:param:%08x[table_v], funOffset:%s, (IDA)funAddr:%p", param, strFunName.c_str(), realAddr);
        } else {
            isInsert = false;
        }
        if (isInsert) {
            logOnceSet.insert(realAddr);
        }
    }
    return funAddr;
}

u_long getClassFunc_off = 0;
u_long process_visualsRequired_off = 0;
void chetoDebug::initHookSys() {
    if (strstr(mCALC->mCGF->mCGD->soname.c_str(), "-949.so")) {
        //36.3.4
        getClassFunc_off = 0x11A6808;// SubstrateHook只能hook内部函数0x11A6864
        //process_visualsRequired_off = 0xF31FB8;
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

    if (process_visualsRequired_off) {
        shadowhook_hook_func_addr((void *) (sobase + process_visualsRequired_off),
                       (void *) new_process_visualsRequired,
                       (void **) &orig_process_visualsRequired);
    }
}