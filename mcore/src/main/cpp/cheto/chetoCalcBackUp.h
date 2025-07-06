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
    int getTeamType(chetoCalc* CALC, int number); //0我方球 1对手球 2小足球, 这里和java有一点区别，这里传的是number，而java传的是ball的index
    chetoBkBallPtr objectAtNumber(int number);

public:
    void initCopy();
    void unInitCopy();
    void resetCopy();

public:
    std::map<int, chetoBkBallPtr> mCopyBallMap;
    int mCopyCount;
};
