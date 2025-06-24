#include "chetoCalc.h"
#include "core/log.h"

chetoCalc::chetoCalc(double width, double height) {
    mWidth = width;
    mHeight = height;

    //
    mCGF = new chetoGameFunc(this);
    mCuePty = new chetoCueProperty();
    mBK = new chetoCalcBackUp();
    mDebug = new chetoDebug(this);

    mTableBD = new chetoNativeBall();
    mScreenBD = new chetoNativeBall();

    pthread_t thread_calc;
    pthread_create(&thread_calc, nullptr, s_routine_calc, (void *) this);
}

chetoCalc::~chetoCalc() {
    delete mCGF;
    delete mCuePty;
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
        if (isCanCalc() && !mCuePty->mIsCalcFinished) {
            handleCollisionBeforeCond();
        } else {
            usleep(1000 * 16); // 16 毫秒, 这个就是在属性变化时的间隔值
        }
    }
}

void chetoCalc::handleCollisionBeforeCond() {
    if (mBK->copyBalls(this)) {
        mDeltaAllSecond = 100.0f;
        u_long ret = handleCollisionBefore();
        // LOGE("cheto-handle:ret:%d", ret);
        exitLoop(ret); // ret为0在exitLoop不处理
    }
}

u_long chetoCalc::handleCollisionBefore() {
    if (!mIsAddFirstPositions) { // 首次添加坐标
        addAllBallPosition();
        mIsAddFirstPositions = true;
    }

    usleep(1000 * 160); // 160 毫秒, 加个临时模拟计算时间吧
    return 1;//1表示成功
}

bool chetoCalc::isCanCalcCore() {
    u_long ret = mCuePty->update(this, mCGF);
    if (ret == 0) {
        return !mCuePty->mIsCalcFinished;// 属性无变化
    }

    exitLoop(2); // 中断退出, 如果属性有变化，比如返回1，也会走到这里，所以不用担心mTableBD->reset()没被调用
    if (ret != 1) { // 自己的cue更新
        mScreenBD->reset();
        return false;
    }
    return true;
}

bool chetoCalc::isCanCalc() {
    bool canCalc = isCanCalcCore();
    return canCalc;
}

void chetoCalc::exitLoop(u_long ret) {
    if (ret == 1) { // 成功了
        mCuePty->mIsCalcFinished = true; // 这个放前面，因为 tableBD2ScreenBD 内部判断了
        tableBD2ScreenBD();
        mIsAddFirstPositions = false;
    } else if (ret == 2) { // 中断退出
        mCuePty->mIsCalcFinished = false;
        mTableBD->reset();
        //mScreenBD->reset();
        mIsAddFirstPositions = false;
    }
}

void chetoCalc::addBallPosition(chetoBkBallPtr ball, int index) {
    int number = ball->getBallNumber();
    double *position = ball->getBallPosition();
    mTableBD->addPosition(index, number, position[0], position[1]);
}

void chetoCalc::addAllBallPosition() {
    for (int i = 0; i < mBK->mCopyCount; ++i) {
        chetoBkBallPtr ball = mBK->mCopyBallMap[i];
        addBallPosition(ball, i);
    }
}

void chetoCalc::tableBD2ScreenBD() {
    // todo
}

void chetoCalc::setScreenInfo(double width, double height) {
    if (mWidth != width || mHeight != height) {
        RLOGE("cheto change screen:{%f-%f},{%f-%f}", mWidth, mHeight, width, height);
        mWidth = width;
        mHeight = height;
    }
}