#pragma once
#include <zconf.h>
#include <map>

class chetoGameFunc;
class chetoCalc;
using namespace std;

class chetoBkBall {
public:
    chetoBkBall();
    void reset();

    int getBallNumber();
    double* getBallPosition();
    double getBallRadius();

public:
    double mPosition[2];
    double mVelocity[2];
    double mSpin[3];
    double mRadius;

    int mIndex;  // 快速记录
    int mNumber; // 64位so显示也是4位，所以是int
    int mTeamId;
    bool mIsSelected; // 被选中的做为击球点
};
typedef chetoBkBall* chetoBkBallPtr;


class chetoCalcBackUp {
public:
    chetoCalcBackUp();
    ~chetoCalcBackUp();

    bool copyBalls(chetoCalc* CALC);
    void copy2ChetoBkBall(chetoCalc* CALC, chetoBkBallPtr ptr, u_long ball);

public:
    void initCopy();
    void unInitCopy();
    void resetCopy();

public:
    std::map<int, chetoBkBallPtr> mCopyBallMap;
    int mCopyCount;
};
