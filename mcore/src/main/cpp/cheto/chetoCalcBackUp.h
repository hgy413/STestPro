#pragma once
#include <zconf.h>
#include <map>

class chetoGameFunc;
class chetoCalc;
using namespace std;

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

class chetoBkBall {
public:
    chetoBkBall();
    void reset();

    int getBallNumber();
    double* getBallPosition();
    double* getBallVelocity();
    double* getBallSpin();
    double getBallRadius();

    bool isMovingOrSpinning();
    bool isMoving();

public:
    double mPosition[2];
    double mVelocity[2];
    double mSpin[3];
    double mRadius; // 小球 3.900000，大球7.840000

    int mIndex;  // 快速记录
    int mNumber; // 64位so显示也是4位，所以是int
    int mTeamType; // 0我方球 1对手球 2小足球
    bool mIsSelected; // 被选中的做为击球点
};
typedef chetoBkBall* chetoBkBallPtr;


class chetoCalcBackUp {
public:
    chetoCalcBackUp();
    ~chetoCalcBackUp();

    bool copyBalls(chetoCalc* CALC);
    void copy2ChetoBkBall(chetoCalc* CALC, chetoBkBallPtr ptr, u_long ball);
    chetoBkBallPtr objectAtNumber(int number);

public:
    void initCopy();
    void unInitCopy();
    void resetCopy();

public:
    std::map<int, chetoBkBallPtr> mCopyBallMap;
    int mCopyCount;

    chetoBkTeamProperties mTeam1Properties; // team1球杆属性
    chetoBkTeamProperties mTeam2Properties; // team2球杆属性
};
