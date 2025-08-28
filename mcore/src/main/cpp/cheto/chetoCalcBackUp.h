#pragma once
#include <zconf.h>
#include <map>

class chetoGameFunc;
class chetoCalc;
using namespace std;

// 球杆属性
class chetoBkTeamProperties {
public:
    chetoBkTeamProperties();
    void reset();
    void init(chetoCalc* CALC, u_long teamSettings_v);

    double getPowerProperty();
    double getAimProperty();
    double getTimeProperty();

    double getPowerLevel();
    double getAimLevel();
    double getTimeLevel();

public:
    double mValues[3]; // 0:力量 1:角度 2:时间
    double mLevels[3]; // 0:力量 1:角度 2:时间
};
typedef chetoBkTeamProperties* chetoBkTeamPropertiesPtr;

class chetoBkBallSettings {
public:
    chetoBkBallSettings();
    void reset();

    double friction();
    double restitution();

public:
    double mFriction;  // 摩擦力, 为0.039999999105930 或 0.070000000298023
    double mRestitution; // 恢复力,为 0.730000019073486 或 0.620000004768372
};
typedef chetoBkBallSettings* chetoBkBallSettingsPtr;

class chetoBkBall {
public:
    chetoBkBall();
    chetoBkBall(chetoCalc* CALC, u_long ball);
    void reset();
    bool updateToBall(chetoCalc* CALC, u_long ball, bool writeIdentity = false);

    double* getBallPosition();
    double* getBallVelocity();
    double* getBallSpin();
    double getBallRadius();
    double getBallMass();
    int getBallNumber();
    int getBallState();

    void setBallPosition(double * position);
    void setBallVelocity(double * velocity);
    void setBallSpin(double * spin);

    bool onTable();
    bool isMovingOrSpinning();
    bool isMoving();
    void stop();
    void move(double movingTime);

public:
    double mPosition[2];
    double mVelocity[2];
    double mSpin[3];
    double mRadius; // 小球 3.900000，大球7.840000
    double mMass;   //  质量,  小球 1.179999947547913，大球 4.130000114440918
    int mState; // 1在桌上，但测试来看，它一直为1，它也是int
    int mNumber; // 64位so显示也是4位，所以是int
    bool mModified; // 是否被修改过
    bool mMovable; // 是否可移动
    chetoBkBallSettings mBallSettings; // 球的物理属性

    //
    int mIndex;  // 快速记录
    int mTeamType; // 0我方球 1对手球 2小足球
    bool mIsSelected; // 被选中的做为击球点
};
typedef chetoBkBall* chetoBkBallPtr;

class chetoCalcBackUp {
public:
    chetoCalcBackUp();
    ~chetoCalcBackUp();

    bool copyBalls(chetoCalc* CALC, u_long table_v);
    bool copyBallsToTable(chetoCalc* CALC, u_long table_v, bool writeIdentity = false);
    void copy2ChetoBkBall(chetoCalc* CALC, chetoBkBallPtr ptr, u_long ball);
    void copy2ChetoBkBallSettings(chetoCalc* CALC, chetoBkBallSettingsPtr ptr, u_long BallSettings_v);
    chetoBkBallPtr objectAtIndex(int index);
    chetoBkBallPtr objectAtNumber(int number);

public:
    void initCopy();
    void unInitCopy();
    void resetCopy();

public:
    std::map<int, chetoBkBallPtr> mCopyBallMap;
    int mCopyCount;
    int mShotGoalState; // 0无进球 1我方进球 2对手进球

    chetoBkTeamProperties mTeam1Properties; // team1球杆属性
    chetoBkTeamProperties mTeam2Properties; // team2球杆属性
};
