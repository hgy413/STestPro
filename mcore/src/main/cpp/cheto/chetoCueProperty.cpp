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
    chetoGameData *CGD = CALC->mCGF->mCGD;
    chetoGameParam* mGP = CALC->mGP;
    int menuStateId = CGF->getMenuStateId();
    if (0 == menuStateId) { // 目前还没有发现menuStateId为0的
        return 2;
    }
    mGP->initParam(menuStateId);
    if (menuStateId != 8 // 在对战匹配中界面和进入table后都会为8,但匹配界面时，table_v为0
        && menuStateId != 18) {
        return 2;
    }
    u_long playgroundNode_v = CGF->playgroundNode();
    if (!isValidPtr(playgroundNode_v)) {
        return 2;
    }
    Gl_type WorldTransform[6] = {0.0};
    CGF->nodeToWorldTransform(WorldTransform, playgroundNode_v);
    if (CGF->isEqual(WorldTransform[0], 0) && CGF->isEqual(WorldTransform[1], 0)
        && CGF->isEqual(WorldTransform[2], 0) && CGF->isEqual(WorldTransform[3], 0)
        && CGF->isEqual(WorldTransform[4], 0) && CGF->isEqual(WorldTransform[5], 0)) {
        // 坐标系有可能还没有初始化完成
        RLOGE("getGameState WorldTransform is zero");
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