#include "chetoCueProperty.h"
#include "chetoCalc.h"
#include "chetoGameFunc.h"

chetoCueProperty::chetoCueProperty() {
    reset();
}

u_long chetoCueProperty::update(chetoCalc* CALC, chetoGameFunc* CGF) {



    // todo
    mIsCalcFinished = false; // 表示本属性还未计算成功过
    return 1;
}

u_long chetoCueProperty::getGameState(chetoCalc* CALC, chetoGameFunc* CGF) {
    chetoGameData *CGD = CALC->mCGF->mCGD;


}

void chetoCueProperty::reset() {
    mIsCalcFinished = false;
}