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

public:
    double mPosition[2];
    double mVelocity[2];
    double mSpin[3];
    double mRadius;

    int mIndex;  // 快速记录
    int mNumber; // 64位so显示也是4位，所以是int
};
typedef chetoBkBall* chetoBkBallPtr;


class chetoCalcBackUp {
public:
    chetoCalcBackUp();
    ~chetoCalcBackUp();

public:
    void initCopy();
    void unInitCopy();
    void resetCopy();

public:
    std::map<int, chetoBkBallPtr> mPuckBallMap;
    int mPuckCount;
};
