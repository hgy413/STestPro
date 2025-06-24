#include "chetoCalc.h"
#include "core/log.h"

chetoCalc::chetoCalc(double width, double height) {
    mWidth = width;
    mHeight = height;

    //
    mCGF = new chetoGameFunc(this);
    mBK = new chetoCalcBackUp();
    mDebug = new chetoDebug(this);

    mTableBD = new chetoNativeBall();
    mScreenBD = new chetoNativeBall();
}

chetoCalc::~chetoCalc() {
    delete mCGF;
    delete mBK;
    delete mDebug;
}

void chetoCalc::setScreenInfo(double width, double height) {
    if (mWidth != width || mHeight != height) {
        RLOGE("cheto change screen:{%f-%f},{%f-%f}", mWidth, mHeight, width, height);
        mWidth = width;
        mHeight = height;
    }
}