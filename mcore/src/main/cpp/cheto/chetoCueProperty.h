#pragma once
#include "chetoGameFunc.h"

class chetoCalc;

class chetoCueProperty {
public:
    chetoCueProperty();

    virtual u_long update(chetoCalc* CALC, chetoGameFunc* CGF); // 如果未更新返回0，已更新返回1，参数未初始化返回其他值
    void reset();

public:
    bool mIsCalcFinished;                // 本次数据是否已计算完成
};


