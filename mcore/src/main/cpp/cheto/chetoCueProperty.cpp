#include "chetoCueProperty.h"

chetoCueProperty::chetoCueProperty() {
    reset();
}

u_long chetoCueProperty::update(chetoCalc* CALC, chetoGameFunc* CGF) {
    // todo
    mIsCalcFinished = false; // 表示本属性还未计算成功过
    return 1;
}

void chetoCueProperty::reset() {
    mIsCalcFinished = false;
}