#include "chetoGameParam.h"
#include "chetoCalc.h"
#include "chetoGameFunc.h"
#include "chetoGameData.h"
#include "chetoCalcBackUp.h"

chetoGameParam::chetoGameParam(chetoCalc* calc) {
    mCalc = calc;
}

bool chetoGameParam::initParamGlobal() {
    if (!mIsInitGlobal) {
        // 不能放在构造函数中，因为这时mCGF还没创建
        mCGD = mCalc->mCGF->mCGD;
        mBK = mCalc->mBK;
        mMainManager = mainManager();
        mGameManager = gameManager();
        mMenuManager = menuManager();
        mAdsManager = adsManager();
        mStateManager = stateManager();
        mIsTableMode = isTableMode(); // 是否是平板模式
        mIsInitGlobal = (mMainManager != 0 && mGameManager != 0 && mMenuManager != 0 && mStateManager != 0);
        if (mIsInitGlobal) {
            RLOGE("initParamGlobal:\n"
                  "mMainManager:%p\n"
                  "mGameManager:%p\n"
                  "mMenuManager:%p\n"
                  "mAdsManager:%p\n"
                  "mStateManager:%p\n"
                  "mIsTableMode:%d\n",
                  mMainManager,
                  mGameManager,
                  mMenuManager,
                  mAdsManager,
                  mStateManager,
                  mIsTableMode);
            initJavaMethodId();
        }
    }
    return mIsInitGlobal;
}

void chetoGameParam::initParam(int menuStateId) {
    if (isInGame(menuStateId)) {
        if (!mIsInGame) { // 初始化一次游戏内部的变量
            initGameParam(true);
            // 记录进入table的时间
            mGameEnterTime = getCurrentSecond();
            RLOGE("游戏开始，记录进入时间: %f", mGameEnterTime);
        }
    } else if (mIsInGame) { // 如果已在游戏中但退出
        mIsInGame = false;
        // 重置table时间
        mGameEnterTime = 0;
        RLOGE("游戏退出，重置进入时间");
        initGameParam(false); // 重置游戏内部的变量
    }
}


void chetoGameParam::initGameParam(bool isInit) {
    if (!isInit) {
        mTable = 0;
        mSoccerControls = 0;
        mFlipped = false;
        mTeam1 = 0;
        mTeam2 = 0;
        mBK->mTeam1Properties.reset();
        mBK->mTeam2Properties.reset();
    } else {
        mTable = table();
        mSoccerControls = soccerControls();
        safe_readex(u_long, mTeam1, mTable, mCGD->Table_mTeam1_off);
        safe_readex(u_long, mTeam2, mTable, mCGD->Table_mTeam2_off);
        safe_readex(bool, mFlipped, mTable, mCGD->Table_mFlipped_off);
        // 在table中没有机会换Team，所以就在这里初始化一次吧
        mBK->mTeam1Properties.init(mCalc, mTeam1);
        mBK->mTeam2Properties.init(mCalc, mTeam2);
        mIsInGame = mTable != 0 && mSoccerControls != 0 && mTeam1 != 0 && mTeam2 != 0; // 如果两个队伍都不为0，则认为在游戏中
    }
    RLOGE("initGameParam:%d\n"
          "mTable:%p\n"
          "mSoccerControls:%p\n"
          "mTeam1:0x%lx\n"
          "mTeam2:0x%lx\n"
          "mFlipped:%d\n",
          isInit,
          mTable,
          mSoccerControls,
          mTeam1,
          mTeam2,
          mFlipped);
}


void chetoGameParam::initJavaMethodId() {
    JNIEnv *env = ensureEnvCreated();
    // 和游戏计算线程在同一线程中初始化
    // todo
}

u_long chetoGameParam::userInfo() {
    // userInfo 会在启动后可能被改变，所以要每次都获取
    if (!mCGD->mIsInit) {
        return 0;
    }

    if (mCGD->userInfo_add_off) {
        safe_read(u_long, userInfo_v, mCGD->sobase, mCGD->userInfo_add_off)
        if (isValidPtr(userInfo_v) && userInfo_v != mUserInfo) {
            // 是否是付费用户
            safe_readex(bool, mIsPayingCustomer, userInfo_v, mCGD->UserInfo_mIsPayingCustomer_off);
            mUserInfo = userInfo_v; // 更新mUserInfo
            RLOGE("userInfo_v:%p, mIsPayingCustomer:%d",
                  userInfo_v,
                  mIsPayingCustomer);
        }

        return userInfo_v;
    }

    return 0;
}

u_long chetoGameParam::mainManager() {
    if (!mCGD->mIsInit) {
        return 0;
    }
    if (mCGD->mainManager_add_off != 0) {
        safe_read(u_long, mainManager_v, mCGD->sobase, mCGD->mainManager_add_off)
        return mainManager_v;
    }

    return 0;
}

u_long chetoGameParam::gameManager() {
    if (!mCGD->mIsInit) {
        return 0;
    }

    if (mCGD->gameManager_add_off) {
        safe_read(u_long, gameManager_v, mCGD->sobase, mCGD->gameManager_add_off)
        return gameManager_v;
    }

    return 0;
}

u_long chetoGameParam::menuManager() {
    if (!mCGD->mIsInit) {
        return 0;
    }

    if (mCGD->menuManager_add_off) {
        safe_read(u_long, menuManager_v, mCGD->sobase, mCGD->menuManager_add_off)
        return menuManager_v;
    }

    return 0;
}

u_long chetoGameParam::adsManager() {
    if (!mCGD->mIsInit) {
        return 0;
    }

    if (mCGD->adsManager_add_off) {
        safe_read(u_long, adsManager_v, mCGD->sobase, mCGD->adsManager_add_off)
        return adsManager_v;
    }

    return 0;
}

u_long chetoGameParam::stateManager() {
    u_long mainManager_v = mainManager();
    if (isValidPtr(mainManager_v)) {
        safe_read(u_long, stateManager_v, mainManager_v, mCGD->MainManager_mStateManager_off)
        return stateManager_v;
    }
    return 0;
}

u_long chetoGameParam::table() {
    u_long gameManager_v = gameManager();
    if (isValidPtr(gameManager_v)) {
        safe_read(u_long, table_v, gameManager_v, mCGD->GameplayManager__table_off)
        return table_v;
    }

    return 0;
}

u_long chetoGameParam::soccerControls() {
    u_long gameManager_v = gameManager();
    if (isValidPtr(gameManager_v)) {
        safe_read(u_long, soccerControls_v, gameManager_v, mCGD->GameplayManager_mSoccerControls_off)
        return soccerControls_v;
    }
    return 0;
}

bool chetoGameParam::isInGame(int menuStateId) {
//    if (menuStateId != 8 // 在对战匹配中界面和进入table后都会为8,但匹配界面时，table_v为0
//        && menuStateId != 174 // PENALTY界面
//        && menuStateId != 57 // 特例：在table中退出，第二次启动直接进入table，这时menuStateId为57
//        && menuStateId != 18) {
//        return false;
//    }

    u_long table_v = table();
    if (!isValidPtr(table_v)) {
        return false;
    }
    safe_read(u_long, playgroundNode_v, table_v, mCGD->Table_mPlaygroundNode_off)
    if (!isValidPtr(playgroundNode_v)) {
        return false;
    }
    mSoccerControls = soccerControls();
    if (!isValidPtr(mSoccerControls)) {
        return false;
    }
    safe_readex(u_long, mTeam1, table_v, mCGD->Table_mTeam1_off);
    safe_readex(u_long, mTeam2, table_v, mCGD->Table_mTeam2_off);
    return mTeam1 != 0 && mTeam2 != 0; // 如果两个队伍id都不为0，则认为在游戏中
}

bool chetoGameParam::isTableMode() {
    safe_read(int, key, mCGD->sobase, mCGD->isTableMode_off)
    return key == 1; // key为1时，表示平板模式
}

bool chetoGameParam::isPayingCustomer() {
    u_long userInfo_v = userInfo();
    if (isValidPtr(userInfo_v)) {
        safe_read(bool, isPayingCustomer, userInfo_v, mCGD->UserInfo_mIsPayingCustomer_off);
        return isPayingCustomer;
    }
    return false;
}

double chetoGameParam::getCurrentSecond() {
    struct timeval tv;
    gettimeofday(&tv, 0);
    return (double) (1000.0f * (double) tv.tv_sec + (double) tv.tv_usec / 1000.0f) / 1000.0f;
}
