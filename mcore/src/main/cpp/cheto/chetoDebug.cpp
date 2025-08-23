#include "chetoDebug.h"
#include "chetoCalc.h"
#include "mystack.h"


chetoDebug::chetoDebug(chetoCalc *calc) {
    mCALC = calc;
    mPVR = new chetoDebugProcessVisualsRequired(this);
    mAngle = new chetoDebugAngle(this);
    mAds = new chetoDebugAds(this);
    mTransform = new chetoDebugTransform(this);
    mFirstCollision = new chetoDebugFirstCollision(this);
    mHandleCollision = new chetoDebugHandleCollision(this);
    mRotateBalls = new chetoDebugRotateBalls(this);
}

chetoDebug::~chetoDebug() {
    delete mPVR;
    delete mAngle;
    delete mAds;
    delete mTransform;
    delete mFirstCollision;
    delete mHandleCollision;
    delete mRotateBalls;
    mPVR = nullptr;
    mAngle = nullptr;
    mAds = nullptr;
    mTransform = nullptr;
    mFirstCollision = nullptr;
    mHandleCollision = nullptr;
    mRotateBalls = nullptr;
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
        u_long adsManager_v = cheto->mCGF->adsManager();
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
        } else if (adsManager_v != 0 && param == adsManager_v) {
            RLOGE("getClassFunc:param:%08x[adsManager_v], funOffset:%s, (IDA)funAddr:%p", param, strFunName.c_str(), realAddr);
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
void chetoDebug::hookSys() {
    if (!mIsEnableDebug || mIsInitHook) {
        return;
    }
    mIsInitHook = true;
    if (shadowhook_get_init_errno() != SHADOWHOOK_ERRNO_OK) {
        shadowhook_init(SHADOWHOOK_MODE_UNIQUE, false);
    }

    if (mCALC->mCGF->mCGD->soname.c_str(), "-961.so") {
        //36.4.1
        //getClassFunc_off = 0x11AE738;// SubstrateHook只能hook内部函数0x11A6864
    }

    u_long sobase = mCALC->mCGF->mCGD->sobase;
    if (getClassFunc_off) {
        shadowhook_hook_func_addr((void *) (sobase + getClassFunc_off),
                       (void *) new_getClassFunc,
                       (void **) &orig_getClassFunc);
    }

    mPVR->hook();
    mAngle->hook();
    mAds->hook();
//    mTransform->hook();
    mFirstCollision->hook();
    mHandleCollision->hook();
    mRotateBalls->hook();
}