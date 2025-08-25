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

    /*
     * 记录当前是我方回合, 我们用一个简单方案在 getGameState 中 判断
     * 1.在 getTeamType 返回0时，我方在拉杆，设置 mIsMyPlayTurn = true;
     * 2.在 getTeamType 返回1时，对方在拉杆，设置 mIsMyPlayTurn = false;
     * 3.在selectedBall为空时，我们先不管，因为这时球可能在移动中，这时有可能是我方还可能是对方turn
     * 这是临时代码，用于测试，不一定完全正确，比如我方turn后，对方直接不拉杆，就会一直认为是我方turn
    */
    bool mIsMyPlayTurn;
};




