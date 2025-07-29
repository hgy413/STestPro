#pragma once
#include "sk_jni.h"

class chetoCalc;
class chetoGameData;
class chetoCalcBackUp;
class chetoGameParam {
public:
    chetoGameParam(chetoCalc *calc);
    bool initParamGlobal();

    void initParam(int menuStateId);

    void initGameParam(bool isInit);

    void initJavaMethodId();

public:
    u_long userInfo();

private:
    u_long mainManager();
    u_long gameManager();
    u_long menuManager();
    u_long adsManager();
    u_long stateManager();
    u_long table();
    u_long soccerControls(); //它会在table真正开始时才会创建，吹哨子的时候
    bool isInGame(int menuStateId);
    bool isTableMode(); // 是否是平板模式
    bool isPayingCustomer(); // 是否是付费用户
    double getCurrentSecond();

public:
    bool mIsInitGlobal = false;             // 是否初始化全局变量
    bool mIsInGame = false;                 // 是否在游戏中
    double mGameEnterTime = 0;              // 记录游戏开始的时间戳（秒）

public:
    u_long mMainManager = 0;
    u_long mGameManager = 0;
    u_long mMenuManager = 0;
    u_long mAdsManager = 0;
    u_long mStateManager = 0;
    u_long mUserInfo = 0; // 用户信息，不要直接使用这个值，因为它可能改变，它用于和mIsPayingCustomer绑定，记录当前用户初始是不是付费用户
    bool mIsPayingCustomer = false; // 记录起始是否是付费用户，因为我们去广告可能改变这个值, 它在mUserInfo更新时同步更新

public:
    u_long mTable = 0;
    u_long mSoccerControls = 0;
    bool mFlipped = false; // 对手先出手，mFlipped 为 1，我方先出手为0
    u_long mTeam1 = 0;
    u_long mTeam2 = 0;
    bool mIsTableMode = false; // 是否是平板模式

public:
    chetoCalc *mCalc;
    chetoGameData *mCGD;
    chetoCalcBackUp* mBK;
};

