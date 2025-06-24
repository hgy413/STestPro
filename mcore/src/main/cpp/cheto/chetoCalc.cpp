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

    pthread_t thread_calc;
    pthread_create(&thread_calc, nullptr, s_routine_calc, (void *) this);
}

chetoCalc::~chetoCalc() {
    delete mCGF;
    delete mBK;
    delete mDebug;
}

void* chetoCalc::s_routine_calc(void *arg) {
    chetoCalc *pThis = (chetoCalc *) arg;
    pThis->routine_calc();
    return 0; // 这不是void，是void*
}

void chetoCalc::routine_calc() {
    routine_calc_ex();
}

void chetoCalc::routine_calc_ex() {
    while (true) {
        if (!mCGF->mCGD->mIsInit) { // 未初始化完成，不做计算
            usleep(1000 * 16);
            continue;
        }
        mBK->copyBalls(this);

        usleep(1000 * 16);
    }
}

void chetoCalc::setScreenInfo(double width, double height) {
    if (mWidth != width || mHeight != height) {
        RLOGE("cheto change screen:{%f-%f},{%f-%f}", mWidth, mHeight, width, height);
        mWidth = width;
        mHeight = height;
    }
}