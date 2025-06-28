#include "chetoDebug.h"
#include "chetoCalc.h"
#include "mystack.h"


chetoDebug::chetoDebug(chetoCalc *calc) {
    mCALC = calc;
    mPVR = new chetoDebugProcessVisualsRequired(this);
}

chetoDebug::~chetoDebug() {
    delete mPVR;
    mPVR = nullptr;
}

HOOK_DEF(double, fixControlsAngle, u_long table_v, char** a2, double angle) {
    double ret = orig_fixControlsAngle(table_v, a2, angle);
    double my_ret = cheto->mCGF->cc_fixControlsAngle(angle);
    if (!cheto->mCGF->isEqual(ret, my_ret)) {// 理论上要相等，不打印
        safe_read(double , unk_1A43BF0, cheto->mCGF->mCGD->sobase, 0x1A43BF0);
        RLOGE("fixControlsAngle:ret:%.15f,my_ret:%.15f,%.15f,%d, unk_1A43BF0:%.15f",
              ret, my_ret, ret - my_ret, cheto->mCGF->isEqual(ret, my_ret), unk_1A43BF0);
    }
    return ret;
}

HOOK_DEF(double, truncateValue,  double value) {
    double ret = orig_truncateValue(value);
    double my_ret = cheto->mCGF->cc_truncateValue(value);
    if (!cheto->mCGF->isEqual(ret, my_ret)) {// 理论上要相等，不打印
        RLOGE("truncateValue:value:%.15f,ret:%.15f,my_ret:%.15f,%.15f,%d",
              value, ret, my_ret, ret - my_ret, cheto->mCGF->isEqual(ret, my_ret));
    }
    return ret;
}

std::set<u_long> logOnceSet;
HOOK_DEF(u_long, getClassFunc, u_long param, char** funOffset) {
    u_long funAddr = orig_getClassFunc(param, funOffset);
    std::string strFunName = *funOffset;
    u_long realAddr = funAddr - cheto->mCGF->mCGD->sobase;
//    if (logOnceSet.find(realAddr) == logOnceSet.end()) {
//        logOnceSet.insert(realAddr);
//        RLOGE("getClassFunc:param:%08x, funOffset:%s, (IDA)funAddr:%p", param, strFunName.c_str(), realAddr);
//    }
    // 只在process_visualsRequired执行期间打印getClassFunc信息
    if (logOnceSet.find(realAddr) == logOnceSet.end()
        && cheto->mDebug->mPVR->mIsInProcessVisualsRequired
        ) {
        u_long mainManager_v = cheto->mCGF->mainManager();
        u_long gameManager_v = cheto->mCGF->gameManager();
        u_long menuManager_v = cheto->mCGF->menuManager();
        u_long stateManager_v = cheto->mCGF->stateManager();
        u_long table_v = cheto->mCGF->table();
        u_long soccerControls_v = cheto->mCGF->soccerControls();
        bool isInsert = true;
        if (mainManager_v !=0 && param == mainManager_v) {
            RLOGE("getClassFunc:param:%08x[mainManager_v], funOffset:%s, (IDA)funAddr:%p", param, strFunName.c_str(), realAddr);
        } else if (gameManager_v != 0 && param == gameManager_v) {
            RLOGE("getClassFunc:param:%08x[gameManager_v], funOffset:%s, (IDA)funAddr:%p", param, strFunName.c_str(), realAddr);
        } else if (menuManager_v != 0 && param == menuManager_v) {
            RLOGE("getClassFunc:param:%08x[menuManager_v], funOffset:%s, (IDA)funAddr:%p", param, strFunName.c_str(), realAddr);
        } else if (stateManager_v != 0 && param == stateManager_v) {
            RLOGE("getClassFunc:param:%08x[stateManager_v], funOffset:%s, (IDA)funAddr:%p", param, strFunName.c_str(), realAddr);
        } else if (table_v != 0 && param == table_v) {
            RLOGE("getClassFunc:param:%08x[table_v], funOffset:%s, (IDA)funAddr:%p", param, strFunName.c_str(), realAddr);
        } else if (soccerControls_v != 0 && param == soccerControls_v) {
            RLOGE("getClassFunc:param:%08x[soccerControls_v], funOffset:%s, (IDA)funAddr:%p", param, strFunName.c_str(), realAddr);
        } else {
            RLOGE("getClassFunc:param:%08x, funOffset:%s, (IDA)funAddr:%p", param, strFunName.c_str(), realAddr);
        }
        if (isInsert) {
            logOnceSet.insert(realAddr);
        }
    }
    return funAddr;
}

u_long getClassFunc_off = 0;
u_long fixControlsAngle_off = 0;
u_long truncateValue_off = 0;
void chetoDebug::hookSys() {
    if (!mIsEnableDebug && mIsInitHook) {
        return;
    }
    mIsInitHook = true;
    if (shadowhook_get_init_errno() != SHADOWHOOK_ERRNO_OK) {
        shadowhook_init(SHADOWHOOK_MODE_UNIQUE, false);
    }

    if (strstr(mCALC->mCGF->mCGD->soname.c_str(), "-949.so")) {
        //36.3.4
        //getClassFunc_off = 0x11A6808;// SubstrateHook只能hook内部函数0x11A6864
        fixControlsAngle_off = 0xf2e400;
        truncateValue_off = 0xD754C8;
    }

    u_long sobase = mCALC->mCGF->mCGD->sobase;
    if (getClassFunc_off) {
        shadowhook_hook_func_addr((void *) (sobase + getClassFunc_off),
                       (void *) new_getClassFunc,
                       (void **) &orig_getClassFunc);
    }

    if (fixControlsAngle_off) {
        shadowhook_hook_func_addr((void *) (sobase + fixControlsAngle_off),
                       (void *) new_fixControlsAngle,
                       (void **) &orig_fixControlsAngle);
    }

    if (truncateValue_off) {
        shadowhook_hook_func_addr((void *) (sobase + truncateValue_off),
                       (void *) new_truncateValue,
                       (void **) &orig_truncateValue);
    }
    mPVR->hook();
}