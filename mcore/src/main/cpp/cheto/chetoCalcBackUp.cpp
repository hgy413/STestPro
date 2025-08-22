#include "chetoCalcBackUp.h"
#include "chetoGameFunc.h"
#include "chetoCalc.h"
#include "chetoGameParam.h"
#include "chetoGameData.h"
#include "core/log.h"

chetoBkTeamProperties::chetoBkTeamProperties() {
   reset();
}

void chetoBkTeamProperties::reset() {
    mValues[0] = mValues[1] = mValues[2] = 0.0; // 力量，角度，时间
    mLevels[0] = mLevels[1] = mLevels[2] = 0.0; // 力量，角度，时间
}

void chetoBkTeamProperties::init(chetoCalc* CALC, u_long teamSettings_v) {
    if (!isValidPtr(teamSettings_v)) {
        return;
    }
    chetoGameData* CGD = CALC->mCGF->mCGD;
    safe_read(u_long, teamProperties_v, teamSettings_v, CGD->SoccerTeamSettings_mProperties_off);
    if (!isValidPtr(teamProperties_v)) {
        return;
    }
    reset();
    // 读取力量，角度，时间
    safe_readex(double, mValues[0], teamProperties_v, CGD->TeamProperties_values_off);
    safe_readex(double, mValues[1], teamProperties_v, CGD->TeamProperties_values_off + 8);
    safe_readex(double, mValues[2], teamProperties_v, CGD->TeamProperties_values_off + 16);

    // 读取力量，角度，时间等级
    safe_readex(double, mLevels[0], teamProperties_v, CGD->TeamProperties_levels_off);
    safe_readex(double, mLevels[1], teamProperties_v, CGD->TeamProperties_levels_off + 8);
    safe_readex(double, mLevels[2], teamProperties_v, CGD->TeamProperties_levels_off + 16);

    RLOGE("chetoBkTeamProperties--init: "
          "Power:%f, Aim:%f, Time:%f, PowerLevel:%f, AimLevel:%f, TimeLevel:%f",
          mValues[0], mValues[1], mValues[2],
          mLevels[0], mLevels[1], mLevels[2]);
}

double chetoBkTeamProperties::getPowerProperty() {
    return mValues[0];
}

double chetoBkTeamProperties::getAimProperty() {
    return mValues[1];
}

double chetoBkTeamProperties::getTimeProperty() {
    return mValues[2];
}

double chetoBkTeamProperties::getPowerLevel() {
    return mLevels[0];
}

double chetoBkTeamProperties::getAimLevel() {
    return mLevels[1];
}

double chetoBkTeamProperties::getTimeLevel() {
    return mLevels[2];
}

chetoBkBall::chetoBkBall() {
    reset();
}

void chetoBkBall::reset() {
    mIndex = -1;
    mNumber = -1;
    mPosition[0] = mPosition[1] = 0.0;
    mVelocity[0] = mVelocity[1] = 0.0;
    mSpin[0] = mSpin[1] = mSpin[2] = 0.0;
    mRadius = 0.0;
    mTeamType = -1; // 默认没有队伍
    mIsSelected = false;
}

int chetoBkBall::getBallNumber() {
    return mNumber;
}

double* chetoBkBall::getBallPosition() {
    return mPosition;
}

double* chetoBkBall::getBallVelocity() {
    return mVelocity;
}

double* chetoBkBall::getBallSpin() {
    return mSpin;
}

double chetoBkBall::getBallRadius() {
    return mRadius;
}

bool chetoBkBall::isMovingOrSpinning() {
    double *velocity = getBallVelocity();
    double *spin = getBallSpin(); // velocity和spin同时为0时，不运动也不转动
    if (velocity[0] == 0.0 && velocity[1] == 0.0
        && spin[0] == 0.0 && spin[1] == 0.0) {
        return spin[2] != 0.0;
    }
    return true;
}

bool chetoBkBall::isMoving() {
    return mVelocity[0] != 0.0 || mVelocity[1] != 0.0;
}

chetoCalcBackUp::chetoCalcBackUp() {
    initCopy();
}

chetoCalcBackUp::~chetoCalcBackUp() {
    unInitCopy();
}

bool chetoCalcBackUp::copyBalls(chetoCalc* CALC) {
    chetoGameFunc* CGF = CALC->mCGF;
    u_long balls_v = CGF->balls();
    if (!isValidPtr(balls_v)) {
        return false;
    }

    resetCopy();
    u_long v20[16] = {0};
    u_long count = CGF->countByEnumeratingWithState(balls_v, v20);
    if (count) {
        u_long table_v = CGF->table();
        safe_read(u_long, mSelectedBall, table_v, CGF->mCGD->Table_mSelectedBall_off);
        do {
            for (int i = 0; i < count; ++i) {
                safe_read(u_long, ball, v20[1], sizeof(u_long) * i);
                if (!isValidPtr(ball)) {
                    return false;
                }
                chetoBkBallPtr ptr = mCopyBallMap[i];
                ptr->mIndex = i; // 快速记录
                copy2ChetoBkBall(CALC, ptr, ball);
                // 记录是否被选中,mSelectedBall可能为0，但isValidPtr(ball) 排除了 ball为0的情况
                ptr->mIsSelected = (ball == mSelectedBall);
                mCopyCount++;
            }
            count = CGF->countByEnumeratingWithState(balls_v, v20);
        } while (count);
    }

    // 在最后循环打印
    if (CALC->mDebug->mIsEnableDebug) {
//        u_long table_v = CGF->table();
//        safe_read(int, mTeam1, table_v, CGF->mCGD->Table_mTeam1_off);
//        safe_read(int, mTeam2, table_v, CGF->mCGD->Table_mTeam2_off);
//        safe_read(bool, mFlipped, table_v, CGF->mCGD->Table_mFlipped_off);
//        RLOGE("ccb--copyBalls start count:%d, mTeam1:%d, mTeam2:%d, mFlipped:%d",
//              mCopyCount, mTeam1, mTeam2, mFlipped);
//        for (int i = 0; i < mCopyCount; ++i) {
//            chetoBkBallPtr ptr = mCopyBallMap[i];
//            RLOGE("ccb--copyBalls ball[%d][%d][%d]:{%f--%f},{%f--%f},{%f--%f--%f},radius:%f",
//                  ptr->mNumber, ptr->mTeamType, ptr->mIsSelected, ptr->mPosition[0], ptr->mPosition[1],
//                  ptr->mVelocity[0], ptr->mVelocity[1],
//                  ptr->mSpin[0], ptr->mSpin[1], ptr->mSpin[2], ptr->mRadius);
//        }
    }
    return mCopyCount > 0; // 返回是否有球数据
}

void chetoCalcBackUp::copy2ChetoBkBall(chetoCalc* CALC, chetoBkBallPtr ptr, u_long ball) {
    chetoGameData* CGD = CALC->mCGF->mCGD;
    // 没有ptr->index
    ptr->mNumber = *(int *) (ball + CGD->Ball_number_off);// number
    ptr->mPosition[0] = *(double *) (ball + CGD->Ball_position_off);// position[0]
    ptr->mPosition[1] = *(double *) (ball + CGD->Ball_position_off + 8);// position[1]
    ptr->mVelocity[0] = *(double *) (ball + CGD->Ball_velocity_off);// velocity[0]
    ptr->mVelocity[1] = *(double *) (ball + CGD->Ball_velocity_off + 8);// velocity[1]
    ptr->mSpin[0] = *(double *) (ball + CGD->Ball_spin_off);// spin[0]
    ptr->mSpin[1] = *(double *) (ball + CGD->Ball_spin_off + 8);// spin[1]
    ptr->mSpin[2] = *(double *) (ball + CGD->Ball_spin_off + 16);// spin[2]
    ptr->mRadius = *(double *) (ball + CGD->Ball_radius_off);
    u_long ballTeamId = *(u_long *) (ball + CGD->Ball_team_off); // 球的队伍类型
    // 如果是小足球
    if (ballTeamId == 0) {
        ptr->mTeamType = 2; // 小足球
    } else {
        // 确定我方队伍ID
        u_long myTeamId;
        chetoGameParam* mGP = CALC->mGP;
        if (mGP->mFlipped == false) {
            myTeamId = mGP->mTeam1; // 我方是team1
        } else {
            myTeamId = mGP->mTeam2; // 我方是team2
        }
        // 判断球是我方还是对手方
        if (ballTeamId == myTeamId) {
            ptr->mTeamType = 0; // 我方球
        } else {
            ptr->mTeamType = 1; // 对手球
        }
    }
}

chetoBkBallPtr chetoCalcBackUp::objectAtNumber(int number) {
    for (map<int, chetoBkBallPtr>::iterator it = mCopyBallMap.begin(); it != mCopyBallMap.end(); it++) {
        if (it->second->getBallNumber() == number) {
            return it->second;
        }
    }
    return nullptr;
}

void chetoCalcBackUp::initCopy() {
    for (int i = 0; i < 30; ++i) {
        chetoBkBallPtr ptr = new chetoBkBall();
        mCopyBallMap.insert(pair<int, chetoBkBallPtr>(i, ptr));
    }
    mCopyCount = 0;
}

void chetoCalcBackUp::unInitCopy() {
    for (map<int, chetoBkBallPtr>::iterator it = mCopyBallMap.begin(); it != mCopyBallMap.end(); it++) {
        delete it->second;
    }
    mCopyBallMap.clear();
    mCopyCount = 0;
}

void chetoCalcBackUp::resetCopy() {
    for (map<int, chetoBkBallPtr>::iterator it = mCopyBallMap.begin(); it != mCopyBallMap.end(); it++) {
        it->second->reset();
    }
    mCopyCount = 0;
}