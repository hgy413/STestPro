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

    u_long selectedBall = CGF->selectedBall();// getGameState中只保留了我方拉杆才会走到这
    safe_read(int, selectedBallNumber, selectedBall, CGF->mCGD->Ball_number_off);
    double power_v = CGF->getControlsPower();
    double angle_v = CGF->getControlsAngle();
    if (CGF->isEqual(mPower, power_v)
        && CGF->isEqual(mAngle, angle_v)
        && selectedBallNumber == mSelectedBallNumber) {
//        RLOGE("chetoCueProperty[cue-same]:{%0.15f--%0.15f}{%d}{%0.15f--%0.15f}{%0.15f--%0.15f--%0.15f}",
//              mPower, mAngle, mSelectedBallNumber,
//              mStartVelocity[0], mStartVelocity[1], mStartSpin[0], mStartSpin[1], mStartSpin[2]);
        return 0;
    }

    // a. 更新属性
    mPower = power_v;
    mAngle = angle_v;
    mSelectedBallNumber = selectedBallNumber;
    CGF->calcFirstVelocity_my(mStartVelocity, mStartSpin, selectedBallNumber, angle_v, power_v);
//    RLOGE("chetoCueProperty[cue-change]:{%0.15f--%0.15f}{%d}{%0.15f--%0.15f}{%0.15f--%0.15f--%0.15f}",
//          mPower, mAngle, mSelectedBallNumber,
//          mStartVelocity[0], mStartVelocity[1], mStartSpin[0], mStartSpin[1], mStartSpin[2]);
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
        mIsMyPlayTurn = false;
        return 2;
    }

    u_long selectedBall = CGF->selectedBall();
    int teamType = CGF->getTeamType(selectedBall);
    mIsMyPlayTurn = (0 == teamType); // teamType为0表示我方球
    if (0 != teamType) {
        return 5;// 没有选中球，或对手在选中球
    }

    if (CGF->wasSomethingMoving()) {
        return 4;
    }

    return 1;
}

void chetoCueProperty::reset() {
    mSelectedBallNumber = -1;
    mPower = mAngle = 0.0f;
    mStartVelocity[0] = mStartVelocity[1] = 0.0f;
    mStartSpin[0] = mStartSpin[1] = mStartSpin[2] = 0.0f;

    mIsCalcFinished = false;
    mIsMyPlayTurn = false;
}