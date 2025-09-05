#include "chetoCalc.h"
#include "core/log.h"

chetoCalc::chetoCalc(double width, double height) {
    mWidth = width;
    mHeight = height;

    // 放在mCGF前面
    mGP = new chetoGameParam(this);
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
    delete mGP;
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
        if (!mGP->initParamGlobal()) { // 在所有计算调用前初始化一次性的全局变量, mGameManager会初始化得有点迟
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
    if (mBK->copyBalls(this, mCGF->table())) {
        mDeltaAllSecond = 100.0f;
        u_long ret = handleCollisionBefore();
        // LOGE("cheto-handle:ret:%d", ret);
        exitLoop(ret); // ret为0在exitLoop不处理
    }
}

u_long chetoCalc::handleCollisionBefore() {
//    if (!mIsAddFirstPositions) { // 首次添加坐标
//        addAllBallPosition();
//        mIsAddFirstPositions = true;
//    }
//
//    usleep(1000 * 160); // 160 毫秒, 加个临时模拟计算时间吧
//    return 1;//1表示成功


    u_long table_v = mCGF->table();
    double oneLoopTime = 0.016;
    double deltaAllTime = mDeltaAllSecond; // 以秒为单位

    do {
        if (!mIsAddFirstPositions) { // 首次添加坐标
            chetoBkBallPtr  selectedPtr = mBK->objectAtNumber(mCuePty->mSelectedBallNumber);
            if (selectedPtr != nullptr ) {
                selectedPtr->setBallVelocity(mCuePty->mStartVelocity);
                RLOGE("handleCollisionBefore set selectedPtr velocity:[%f, %f]",selectedPtr->mVelocity[0], selectedPtr->mVelocity[1]);
            } else {
                RLOGE("handleCollisionBefore set selectedPtr is nullptr");
            }
            addAllBallPosition();
            mIsAddFirstPositions = true;
        }

        if (!mCGF->process_visualsRequired_my(mBK, table_v, oneLoopTime, true,
                                              [this](chetoBkBallPtr ball) {
                                                  if (!ball) return;
                                                  addBallPosition(ball, ball->mIndex);
                                              })) {
            RLOGE("handleCollisionBefore return 1 : %f", mDeltaAllSecond - deltaAllTime);
            addAllBallPosition();
            return 1; // 计算完成
        }
        deltaAllTime = deltaAllTime - oneLoopTime; // 还剩余的时间
    } while (deltaAllTime > oneLoopTime);
    RLOGE("handleCollisionBefore return 0");
    return 0;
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
    double radius = ball->getBallRadius();
    mTableBD->addPosition(index, number, radius, ball->mTeamType, ball->mIsSelected, position[0], position[1]);
}

void chetoCalc::addAllBallPosition() {
    for (int i = 0; i < mBK->mCopyCount; ++i) {
        chetoBkBallPtr ball = mBK->mCopyBallMap[i];
        addBallPosition(ball, i);
    }
    mTableBD->mTableInfo.mFlipped = mGP->mFlipped;
}

void chetoCalc::tableBD2ScreenBD() {
    if (mWidth != 0.0f && mHeight != 0.0f && mCuePty->mIsCalcFinished) {
        for (int i = 0; i < mBK->mCopyCount; ++i) {
            mScreenBD->mBalls[i].reset(); // 只清 ball
            double zeroPos[2] = {0.0, 0.0};
            Gl_type zero_gl[2] = {0, 0};
            mCGF->Table_Positon_2_GL_Position(&zero_gl[0], &zero_gl[1],
                                              zeroPos[0],
                                              zeroPos[1]);
            Gl_type zero_screen[2] = {-1, -1};
            mCGF->GL_Positon_2_Screen_Position(&zero_screen[0], &zero_screen[1], zero_gl[0],
                                               zero_gl[1], mWidth, mHeight);
            double radiusPos[2] = {0.0, mTableBD->mBalls[i].mRadius};
            Gl_type radius_gl[2] = {0, 0};
            mCGF->Table_Positon_2_GL_Position(&radius_gl[0], &radius_gl[1],
                                              radiusPos[0],
                                              radiusPos[1]);
            Gl_type radius_screen[2] = {-1, -1};
            mCGF->GL_Positon_2_Screen_Position(&radius_screen[0], &radius_screen[1], radius_gl[0],
                                               radius_gl[1], mWidth, mHeight);
            // 使用欧几里得距离计算半径，更准确地表示两点间距离,这样无论坐标系如何旋转或变换，都能正确计算出半径在屏幕上的实际大小
            double ball_radius_screen = sqrt(pow(radius_screen[0] - zero_screen[0], 2) +
                                 pow(radius_screen[1] - zero_screen[1], 2));
            // ball[0]:[1141.000000--540.000000], radius:22.386597， radius2:22.386597
            // ball[1]:[1141.000000--540.000000], radius:45.002808， radius2:45.002808
//            RLOGE("chetoCalc:tableBD2ScreenBD:ball[%d]:[%f--%f], ball_radius_screen:%f",
//                  mTableBD->mBalls[i].mIndex, zero_screen[0], zero_screen[1], ball_radius_screen);
            for (int ptIndx = 0; ptIndx < mTableBD->mBalls[i].mPts.size(); ++ptIndx) {
                Gl_type pts_gl[2] = {0, 0};
                mCGF->Table_Positon_2_GL_Position(&pts_gl[0], &pts_gl[1],
                                                  mTableBD->mBalls[i].mPts[ptIndx]->x,
                                                  mTableBD->mBalls[i].mPts[ptIndx]->y);
                Gl_type pts_screen[2] = {-1, -1};
                mCGF->GL_Positon_2_Screen_Position(&pts_screen[0], &pts_screen[1], pts_gl[0],
                                                   pts_gl[1], mWidth, mHeight);
                mScreenBD->addPosition(mTableBD->mBalls[i].mIndex, mTableBD->mBalls[i].mNumber,
                                       ball_radius_screen,
                                       mTableBD->mBalls[i].mTeamType,
                                        mTableBD->mBalls[i].mIsSelected,
                                       pts_screen[0], pts_screen[1]);
//                RLOGE("chetoCalc:tableBD2ScreenBD:ball[%d]:[%f->%f][[%d](%f,%f)->(%f,%f)]",
//                      mTableBD->mBalls[i].mIndex, mTableBD->mBalls[i].mRadius, ball_radius_screen, ptIndx,
//                      mTableBD->mBalls[i].mPts[ptIndx]->x,mTableBD->mBalls[i].mPts[ptIndx]->y, pts_screen[0], pts_screen[1]);
            }
        }

        // tableShape - 先重置屏幕坐标的 mTableShape
        for (int i = 0; i < mScreenBD->mTableInfo.mTableShape.size(); ++i) {
            delete mScreenBD->mTableInfo.mTableShape[i];
        }
        mScreenBD->mTableInfo.mTableShape.clear();
        
        u_long tableShape_v = mCGF->tableShape();
        if (isValidPtr(tableShape_v)) {
            u_long mem[2] = {0};
            mem[0] = *(u_long *) tableShape_v;
            mem[1] = *(u_long *) (tableShape_v + sizeof(u_long));

            if (isValidPtr(mem[0]) && mem[1] > mem[0]) {
                u_long addsBase = mem[0];  // 基地址
                u_long size = (mem[1] - mem[0]) >> 4;  // 遍历 vector<MCNumberPoint>，每个元素大小16字节（double x, double y）
                for (u_long i = 0; i < size; ++i) {
                    double x = *(double *)(addsBase + i * 16);
                    double y = *(double *)(addsBase + i * 16 + 8);
                    
                    // 转换为 GL 坐标
                    Gl_type gl_pos[2] = {0, 0};
                    mCGF->Table_Positon_2_GL_Position(&gl_pos[0], &gl_pos[1], x, y);
                    
                    // 转换为屏幕坐标
                    Gl_type screen_pos[2] = {0, 0};
                    mCGF->GL_Positon_2_Screen_Position(&screen_pos[0], &screen_pos[1], 
                                                       gl_pos[0], gl_pos[1], 
                                                       mWidth, mHeight);
                    
                    // 保存到 ScreenBD
                    mScreenBD->mTableInfo.mTableShape.push_back(new chetoPoint(screen_pos[0], screen_pos[1]));
//
//                    // 打印最终的屏幕坐标值
//                    RLOGE("TableShape点 %lu: 桌面坐标(%.6f, %.6f) -> 屏幕坐标(%.6f, %.6f)",
//                          i, x, y, screen_pos[0], screen_pos[1]);
                }
            }
        }

        mScreenBD->mBallCount = mTableBD->mBallCount = mBK->mCopyCount;
        mScreenBD->mTableInfo.mFlipped = mTableBD->mTableInfo.mFlipped;
    }
}

void chetoCalc::setScreenInfo(double width, double height) {
    if (mWidth != width || mHeight != height) {
        RLOGE("cheto change screen:{%f-%f},{%f-%f}", mWidth, mHeight, width, height);
        mWidth = width;
        mHeight = height;
        mScreenBD->reset();
        if (mCuePty->mIsCalcFinished) { // 重新计算
            tableBD2ScreenBD();
        }
    }
}