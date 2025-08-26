#include "chetoCollision.h"
#include "chetoCalc.h"

chetoBallBallCollision::chetoBallBallCollision()
        : chetoCollision(Collision_BallBall), mBallA(nullptr), mBallB(nullptr) {
}

bool chetoBallBallCollision::cmpSysCollision(u_long collision_v, chetoCalc* calc) {
    if (!collision_v || !calc) {
        return false;
    }

    chetoGameData* mCGD = calc->mCGF->mCGD;

    // 提取系统碰撞数据
    double sys_time = *(double*)(collision_v + mCGD->Collision_mTime_off);
    double sys_force = *(double*)(collision_v + mCGD->Collision_mForce_off);
    u_long sys_ballA_v = *(u_long*)(collision_v + mCGD->BallBallCollision_mBallA_off);
    u_long sys_ballB_v = *(u_long*)(collision_v + mCGD->BallBallCollision_mBallB_off);

    // 比较时间
    if (!calc->mCGF->isEqual(mTime, sys_time)) {
        RLOGE("[BallBallCollision] Time mismatch: my=%.15f, sys=%.15f", mTime, sys_time);
        return false;
    }

    // 比较力道
    if (!calc->mCGF->isEqual(mForce, sys_force)) {
        RLOGE("[BallBallCollision] Force mismatch: my=%.15f, sys=%.15f", mForce, sys_force);
        return false;
    }

    // 比较球A
    if (mBallA) {
        int sys_ballA_number = *(int*)(sys_ballA_v + mCGD->Ball_number_off);
        if (mBallA->getBallNumber() != sys_ballA_number) {
            RLOGE("[BallBallCollision] BallA number mismatch: my=%d, sys=%d",
                  mBallA->getBallNumber(), sys_ballA_number);
            return false;
        }
        std::string cmpResult = calc->mDebug->printCmpOsBall_s("[BallBallCollision-BallA]", sys_ballA_v, mBallA);
        RLOGE("%s", cmpResult.c_str());
    }

    // 比较球B
    if (mBallB) {
        int sys_ballB_number = *(int*)(sys_ballB_v + mCGD->Ball_number_off);
        if (mBallB->getBallNumber() != sys_ballB_number) {
            RLOGE("[BallBallCollision] BallB number mismatch: my=%d, sys=%d",
                  mBallB->getBallNumber(), sys_ballB_number);
            return false;
        }
        std::string cmpResult = calc->mDebug->printCmpOsBall_s("[BallBallCollision-BallB]", sys_ballB_v, mBallB);
        RLOGE("%s", cmpResult.c_str());
    }

    return true;
}

chetoBallLineCollision::chetoBallLineCollision()
        : chetoCollision(Collision_BallLine), mBall(nullptr), mAngle(0.0), mPointA{0.0, 0.0}, mPointB{0.0, 0.0} {
}

bool chetoBallLineCollision::cmpSysCollision(u_long collision_v, chetoCalc* calc) {
    if (!collision_v || !calc) {
        return false;
    }

    chetoGameData* mCGD = calc->mCGF->mCGD;

    // 提取系统碰撞数据
    double sys_time = *(double*)(collision_v + mCGD->Collision_mTime_off);
    double sys_force = *(double*)(collision_v + mCGD->Collision_mForce_off);
    u_long sys_ball_v = *(u_long*)(collision_v + mCGD->BallCollision_mBall_off);
    double sys_angle = *(double*)(collision_v + mCGD->BallLineCollision_mAngle_off);
    double sys_pointA_x = *(double*)(collision_v + mCGD->BallLineCollision_mPointA_off);
    double sys_pointA_y = *(double*)(collision_v + mCGD->BallLineCollision_mPointA_off + 8);
    double sys_pointB_x = *(double*)(collision_v + mCGD->BallLineCollision_mPointB_off);
    double sys_pointB_y = *(double*)(collision_v + mCGD->BallLineCollision_mPointB_off + 8);

    // 比较时间
    if (!calc->mCGF->isEqual(mTime, sys_time)) {
        RLOGE("[BallLineCollision] Time mismatch: my=%.15f, sys=%.15f", mTime, sys_time);
        return false;
    }

    // 比较力道
    if (!calc->mCGF->isEqual(mForce, sys_force)) {
        RLOGE("[BallLineCollision] Force mismatch: my=%.15f, sys=%.15f", mForce, sys_force);
        return false;
    }

    // 比较角度
    if (!calc->mCGF->isEqual(mAngle, sys_angle)) {
        RLOGE("[BallLineCollision] Angle mismatch: my=%.15f, sys=%.15f", mAngle, sys_angle);
        return false;
    }

    // 比较点A
    if (!calc->mCGF->isEqual(mPointA[0], sys_pointA_x) || !calc->mCGF->isEqual(mPointA[1], sys_pointA_y)) {
        RLOGE("[BallLineCollision] PointA mismatch: my={%.15f,%.15f}, sys={%.15f,%.15f}",
              mPointA[0], mPointA[1], sys_pointA_x, sys_pointA_y);
        return false;
    }

    // 比较点B
    if (!calc->mCGF->isEqual(mPointB[0], sys_pointB_x) || !calc->mCGF->isEqual(mPointB[1], sys_pointB_y)) {
        RLOGE("[BallLineCollision] PointB mismatch: my={%.15f,%.15f}, sys={%.15f,%.15f}",
              mPointB[0], mPointB[1], sys_pointB_x, sys_pointB_y);
        return false;
    }

    // 比较球
    if (mBall) {
        int sys_ball_number = *(int*)(sys_ball_v + mCGD->Ball_number_off);
        if (mBall->getBallNumber() != sys_ball_number) {
            RLOGE("[BallLineCollision] Ball number mismatch: my=%d, sys=%d",
                  mBall->getBallNumber(), sys_ball_number);
            return false;
        }
        std::string cmpResult = calc->mDebug->printCmpOsBall_s("[BallLineCollision-Ball]", sys_ball_v, mBall);
        RLOGE("%s", cmpResult.c_str());
    }

    return true;
}

chetoBallPointCollision::chetoBallPointCollision()
        : chetoCollision(Collision_BallPoint), mBall(nullptr), mPoint{0.0, 0.0} {
}

bool chetoBallPointCollision::cmpSysCollision(u_long collision_v, chetoCalc* calc) {
    if (!collision_v || !calc) {
        return false;
    }

    chetoGameData* mCGD = calc->mCGF->mCGD;

    // 提取系统碰撞数据
    double sys_time = *(double*)(collision_v + mCGD->Collision_mTime_off);
    double sys_force = *(double*)(collision_v + mCGD->Collision_mForce_off);
    u_long sys_ball_v = *(u_long*)(collision_v + mCGD->BallCollision_mBall_off);
    double sys_point_x = *(double*)(collision_v + mCGD->BallPointCollision_mPoint_off);
    double sys_point_y = *(double*)(collision_v + mCGD->BallPointCollision_mPoint_off + 8);

    // 比较时间
    if (!calc->mCGF->isEqual(mTime, sys_time)) {
        RLOGE("[BallPointCollision] Time mismatch: my=%.15f, sys=%.15f", mTime, sys_time);
        return false;
    }

    // 比较力道
    if (!calc->mCGF->isEqual(mForce, sys_force)) {
        RLOGE("[BallPointCollision] Force mismatch: my=%.15f, sys=%.15f", mForce, sys_force);
        return false;
    }

    // 比较点
    if (!calc->mCGF->isEqual(mPoint[0], sys_point_x) || !calc->mCGF->isEqual(mPoint[1], sys_point_y)) {
        RLOGE("[BallPointCollision] Point mismatch: my={%.15f,%.15f}, sys={%.15f,%.15f}",
              mPoint[0], mPoint[1], sys_point_x, sys_point_y);
        return false;
    }

    // 比较球
    if (mBall) {
        int sys_ball_number = *(int*)(sys_ball_v + mCGD->Ball_number_off);
        if (mBall->getBallNumber() != sys_ball_number) {
            RLOGE("[BallPointCollision] Ball number mismatch: my=%d, sys=%d",
                  mBall->getBallNumber(), sys_ball_number);
            return false;
        }
        std::string cmpResult = calc->mDebug->printCmpOsBall_s("[BallPointCollision-Ball]", sys_ball_v, mBall);
        RLOGE("%s", cmpResult.c_str());
    }

    return true;
}
