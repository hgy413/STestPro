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

//--------------------------------------------------------------------------------------------------------------------
chetoBkBallSettings::chetoBkBallSettings() {
    reset();
}

void chetoBkBallSettings::reset() {
    mFriction = 0.0;
    mRestitution = 0.0;
}

double chetoBkBallSettings::friction() {
    return mFriction;
}

double chetoBkBallSettings::restitution() {
    return mRestitution;
}

//--------------------------------------------------------------------------------------------------------------------
chetoBkBall::chetoBkBall() {
    reset();
}

chetoBkBall::chetoBkBall(chetoCalc *CALC, u_long ball) {
    reset();  // 先重置
    if (CALC && ball) {
        CALC->mBK->copy2ChetoBkBall(CALC, this, ball);  // 复用拷贝函数
        safe_read(u_long, ballSettings, ball, CALC->mCGF->mCGD->Ball_settings_off);
        CALC->mBK->copy2ChetoBkBallSettings(CALC, &mBallSettings, ballSettings);
    }
}

void chetoBkBall::reset() {
    mPosition[0] = mPosition[1] = 0.0;
    mVelocity[0] = mVelocity[1] = 0.0;
    mSpin[0] = mSpin[1] = mSpin[2] = 0.0;
    mRadius = 7.840000;
    mMass   = 4.130000114440918;
    mNumber = -1;
    mState = 0;
    mModified = false;
    mMovable = false;
    mBallSettings.reset();

    //
    mIndex = -1;
    mTeamType = -1; // 默认没有队伍
    mIsSelected = false;
}

// 默认只写“运动学字段”；需要时把 writeIdentity=true 再写身份字段和 settings
bool chetoBkBall::updateToBall(chetoCalc* CALC, u_long ball, bool writeIdentity /*=false*/) {
    if (!CALC || !isValidPtr(ball)) {
        RLOGE("updateToBall: CALC or ball invalid");
        return false;
    }

    chetoGameData* CGD = CALC->mCGF->mCGD;

    // 运动学字段
    *(double*)(ball + CGD->Ball_position_off)        = mPosition[0];
    *(double*)(ball + CGD->Ball_position_off + 8)    = mPosition[1];
    *(double*)(ball + CGD->Ball_velocity_off)        = mVelocity[0];
    *(double*)(ball + CGD->Ball_velocity_off + 8)    = mVelocity[1];
    *(double*)(ball + CGD->Ball_spin_off)            = mSpin[0];
    *(double*)(ball + CGD->Ball_spin_off + 8)        = mSpin[1];
    *(double*)(ball + CGD->Ball_spin_off + 16)       = mSpin[2];
    *(bool  *)(ball + CGD->Ball_modified_off)        = mModified;
    *(bool  *)(ball + CGD->Ball_movable_off)         = mMovable;
    *(int   *)(ball + CGD->Ball_state_off)           = mState;

    if (writeIdentity) {
        // 身份字段（可选）
        *(double*)(ball + CGD->Ball_radius_off)      = mRadius;
        *(double*)(ball + CGD->Ball_mass_off)        = mMass;
        *(int   *)(ball + CGD->Ball_number_off)      = mNumber;

        // BallSettings（可选）
        u_long ballSettings_v = *(u_long*)(ball + CGD->Ball_settings_off);
        if (isValidPtr(ballSettings_v)) {
            *(double*)(ballSettings_v + CGD->BaseSoccerBallSettings_mFriction_off)    = mBallSettings.mFriction;
            *(double*)(ballSettings_v + CGD->BaseSoccerBallSettings_mRestitution_off) = mBallSettings.mRestitution;
        }
    }

    return true;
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

double chetoBkBall::getBallMass() {
    return mMass;
}

int chetoBkBall::getBallNumber() {
    return mNumber;
}

int chetoBkBall::getBallState() {
    return mState;
}

void chetoBkBall::setBallPosition(double * position) {
    mPosition[0] = position[0];
    mPosition[1] = position[1];
}

void chetoBkBall::setBallVelocity(double * velocity) {
    mVelocity[0] = velocity[0];
    mVelocity[1] = velocity[1];
}

void chetoBkBall::setBallSpin(double * spin) {
    mSpin[0] = spin[0];
    mSpin[1] = spin[1];
    mSpin[2] = spin[2];
}

bool chetoBkBall::onTable() {
    return mState == 1; // 1在桌上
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

void chetoBkBall::stop() {
    mVelocity[0] = mVelocity[1] = 0;
    mSpin[0] = mSpin[1] = mSpin[2] = 0;
}

void chetoBkBall::move(double movingTime) {
    double *velocity = getBallVelocity();
    if (velocity[0] != 0.0f) {
        double *position = getBallPosition();
        double endPosition[2] = {
                position[0] + velocity[0] * movingTime,
                position[1] + velocity[1] * movingTime
        };
        setBallPosition(endPosition);
        mModified = true;
    }
}

//--------------------------------------------------------------------------------------------------------------------
chetoCalcBackUp::chetoCalcBackUp() {
    initCopy();
}

chetoCalcBackUp::~chetoCalcBackUp() {
    unInitCopy();
}

bool chetoCalcBackUp::copyBalls(chetoCalc* CALC, u_long table_v) {
    chetoGameFunc* CGF = CALC->mCGF;
    safe_read(u_long, balls_v, table_v, CGF->mCGD->Table_mBalls_off)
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
                safe_read(u_long, ballSettings, ball, CGF->mCGD->Ball_settings_off);
                copy2ChetoBkBallSettings(CALC, &ptr->mBallSettings, ballSettings);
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
//            RLOGE("%s", CALC->mDebug->printOwnBall_s("ccb--copyBalls", ptr).c_str());
//        }
    }
    return mCopyCount > 0; // 返回是否有球数据
}

bool chetoCalcBackUp::copyBallsToTable(chetoCalc* CALC, u_long table_v, bool writeIdentity /*=false*/) {
    if (!CALC || !isValidPtr(table_v)) {
        RLOGE("copyBallsToTable: CALC or table_v invalid");
        return false;
    }

    chetoGameFunc* CGF = CALC->mCGF;
    chetoGameData* CGD = CGF->mCGD;

    // 获取table中的balls
    safe_read(u_long, balls_v, table_v, CGD->Table_mBalls_off);
    if (!isValidPtr(balls_v)) {
        RLOGE("copyBallsToTable: table balls is null");
        return false;
    }

    // 遍历系统table的balls
    u_long v20[16] = {0};
    u_long sysCount = CGF->countByEnumeratingWithState(balls_v, v20);

    if (sysCount <= 0 || mCopyCount <= 0) {
        RLOGE("copyBallsToTable: no balls to copy, sysCount=%d, mCopyCount=%d", sysCount, mCopyCount);
        return false;
    }

    if (sysCount != mCopyCount) {
        RLOGE("copyBallsToTable: ball count mismatch, sysCount=%d, mCopyCount=%d", sysCount, mCopyCount);
        return false;
    }

    int updatedCount = 0;
    if (sysCount > 0) {
        do {
            for (int i = 0; i < sysCount; ++i) {
                safe_read(u_long, sysBall, v20[1], sizeof(u_long) * i);

                if (isValidPtr(sysBall)) {
                    // 获取系统球的number
                    int sysBallNumber = *(int *)(sysBall + CGD->Ball_number_off);

                    // 使用objectAtNumber通过ball number获取对应的备份球
                    chetoBkBallPtr backupBall = objectAtNumber(sysBallNumber);

                    if (backupBall != nullptr) {
                        // 使用updateToBall将备份球数据写入系统球
                        if (backupBall->updateToBall(CALC, sysBall, writeIdentity)) {
                            updatedCount++;
                        } else {
                            RLOGE("copyBallsToTable: failed to update ball number[%d]", sysBallNumber);
                        }
                    } else {
                        RLOGE("copyBallsToTable: backup ball number[%d] not found", sysBallNumber);
                    }
                }
            }
            sysCount = CGF->countByEnumeratingWithState(balls_v, v20);
        } while (sysCount > 0);
    }

    if (cheto->mDebug->mIsEnableDebug)  {
        RLOGE("copyBallsToTable finish, updatedCount:%d", updatedCount);
    }

    return updatedCount > 0;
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
    ptr->mMass   = *(double *) (ball + CGD->Ball_mass_off);
    ptr->mState = *(int *) (ball + CGD->Ball_state_off);// state
    ptr->mModified = *(bool *) (ball + CGD->Ball_modified_off);
    ptr->mMovable = *(bool *) (ball + CGD->Ball_movable_off);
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

void chetoCalcBackUp::copy2ChetoBkBallSettings(chetoCalc* CALC, chetoBkBallSettingsPtr ptr, u_long BallSettings_v) {
    if (!isValidPtr(BallSettings_v)) {
        ptr->mFriction = 0.0;
        ptr->mRestitution = 0.0;
        return;
    }
    chetoGameData* CGD = CALC->mCGF->mCGD;
    safe_readex(double, ptr->mFriction, BallSettings_v, CGD->BaseSoccerBallSettings_mFriction_off);
    safe_readex(double, ptr->mRestitution, BallSettings_v, CGD->BaseSoccerBallSettings_mRestitution_off);
}

chetoBkBallPtr chetoCalcBackUp::objectAtIndex(int index) {
    if (index >= 0 && index < mCopyCount) {
        return mCopyBallMap[index];
    }
    RLOGE("ccc---objectAtIndex failed:%d", index);
    return nullptr;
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
    mShotGoalState = 0;
}

void chetoCalcBackUp::unInitCopy() {
    for (map<int, chetoBkBallPtr>::iterator it = mCopyBallMap.begin(); it != mCopyBallMap.end(); it++) {
        delete it->second;
    }
    mCopyBallMap.clear();
    mCopyCount = 0;
    mShotGoalState = 0;
}

void chetoCalcBackUp::resetCopy() {
    for (map<int, chetoBkBallPtr>::iterator it = mCopyBallMap.begin(); it != mCopyBallMap.end(); it++) {
        it->second->reset();
    }
    mCopyCount = 0;
    mShotGoalState = 0;
}