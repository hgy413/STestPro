#include "chetoCueProperty.h"
#include "chetoCalc.h"
#include "chetoGameFunc.h"

chetoCueProperty::chetoCueProperty() {
    reset();
}

u_long chetoCueProperty::update(chetoCalc* CALC, chetoGameFunc* CGF) {
    u_long curState = getGameState(CALC, CGF);
    if (1 != curState) {
        return curState;
    }

    // todo
    mIsCalcFinished = false; // 表示本属性还未计算成功过
    return 1;
}

u_long chetoCueProperty::getGameState(chetoCalc* CALC, chetoGameFunc* CGF) {
    chetoGameParam* mGP = CALC->mGP;
    int menuStateId = CGF->getMenuStateId();
    if (0 == menuStateId) { // 目前还没有发现menuStateId为0的
        return 2;
    }
    CGF->setIsPayingCustomer(true); // 设置为付费用户，避免广告
    mGP->initParam(menuStateId);
    if (!mGP->mIsInGame) {
        return 2;
    }

    if (CGF->wasSomethingMoving()) {
        return 4;
    }

    return 1;
}

void chetoCueProperty::reset() {
    mIsCalcFinished = false;
}