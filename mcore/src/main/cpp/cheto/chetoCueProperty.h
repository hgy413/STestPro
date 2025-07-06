#pragma once
#include "chetoGameFunc.h"

class chetoCalc;
class chetoGameFunc;
class chetoCueProperty {
public:
    chetoCueProperty();

    virtual u_long update(chetoCalc* CALC, chetoGameFunc* CGF); // 如果未更新返回0，已更新返回1，参数未初始化返回其他值
    u_long getGameState(chetoCalc* CALC, chetoGameFunc* CGF); // 满足我方击球 + 球静止 时返回1
    void reset();

public:
    // 力量，角度
    int mSelectedBallNumber;             // 选中的球的编号

    double mPower;
    double mAngle;

    // 首次击球的cue数据
    double mStartVelocity[2];
    double mStartSpin[3];                // 旋转数据,默认都是0

    bool mIsCalcFinished;                // 本次数据是否已计算完成
};




