#include "chetoCalcBackUp.h"
#include "chetoGameFunc.h"
#include "chetoCalc.h"
#include "core/log.h"

chetoBkBall::chetoBkBall() {
    reset();
}

void chetoBkBall::reset() {
    mIndex = -1;
    mNumber = -1;
    mPosition[0] = mPosition[1] = 0.0;
    mVelocity[0] = mVelocity[1] = 0.0;
    mSpin[0] = mSpin[1] = mSpin[2] = 0.0;
    mRadius = 0.0;
}


chetoCalcBackUp::chetoCalcBackUp() {
    initCopy();
}

chetoCalcBackUp::~chetoCalcBackUp() {
    unInitCopy();
}

void chetoCalcBackUp::initCopy() {
    for (int i = 0; i < 30; ++i) {
        chetoBkBallPtr ptr = new chetoBkBall();
        mPuckBallMap.insert(pair<int, chetoBkBallPtr>(i, ptr));
    }
}

void chetoCalcBackUp::unInitCopy() {
    for (map<int, chetoBkBallPtr>::iterator it = mPuckBallMap.begin(); it != mPuckBallMap.end(); it++) {
        delete it->second;
    }
    mPuckBallMap.clear();
}

void chetoCalcBackUp::resetCopy() {
    for (map<int, chetoBkBallPtr>::iterator it = mPuckBallMap.begin(); it != mPuckBallMap.end(); it++) {
        it->second->reset();
    }
}