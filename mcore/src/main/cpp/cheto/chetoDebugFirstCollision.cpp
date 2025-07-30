#include "chetoDebugFirstCollision.h"
#include "chetoCalc.h"
#include "chetoDebug.h"
#include "chetoGameFunc.h"
#include "mystack.h"

HOOK_DEF(u_long, findFirstCollision, u_long table_v, char**a2, double oneLoopTime) {
    //RLOGE("findFirstCollision:table_v:%08x, oneLoopTime:%f", table_v, oneLoopTime);
    cheto->mDebug->mFirstCollision->mIsInFirstCollision = true;
    //u_long ret = orig_findFirstCollision(table_v, a2, oneLoopTime);
    u_long ret = cheto->mCGF->cc_findFirstCollision(oneLoopTime);
    cheto->mDebug->mFirstCollision->mIsInFirstCollision = false;
    if (ret) {
        RLOGE("findFirstCollision:ret:%lx", ret);
    }
    return ret;
}

HOOK_DEF(u_long , findFirstCollisionBall_timeSliceFraction, u_long table_v, char** a2, u_long moveBall,double remainTime) {
    //RLOGE("findFirstCollisionBall_timeSliceFraction:table_v:%08x, ball:%08x, remainTime:%f", table_v, moveBall, remainTime);
    u_long ret = cheto->mCGF->cc_findFirstCollisionBall_timeSliceFraction(table_v, moveBall, remainTime);
   // u_long ret = orig_findFirstCollisionBall_timeSliceFraction(table_v, a2, moveBall, remainTime);
    if (ret) {
        RLOGE("findFirstCollisionBall_timeSliceFraction:ret:%08x", ret);
    }
    return ret;
}

HOOK_DEF(double, getTimeB2Ball, u_long moveBall_v, u_long ball_v, double time) {

    chetoBkBallPtr chetoMoveBallPtr = new chetoBkBall();
    chetoBkBallPtr chetoBallPtr = new chetoBkBall();
    cheto->mBK->copy2ChetoBkBall(cheto, chetoMoveBallPtr, moveBall_v);
    cheto->mBK->copy2ChetoBkBall(cheto, chetoBallPtr, ball_v);
    double my_ret = cheto->mCGF->getTimeB2Ball_my(chetoMoveBallPtr, chetoBallPtr, time);
    //double ret = orig_getTimeB2Ball(moveBall_v, ball_v, time);
//    if (!cheto->mCGF->isEqual(ret, my_ret))
//    {// 理论上要相等，不打印
//        //if (!cheto->mCGF->isEqual(ret, DBL_MAX))
//        {
//            RLOGE("getTimeB2Ball:ret:%.15f,my_ret:%.15f,%.15f,%d",
//                  ret, my_ret, ret - my_ret, cheto->mCGF->isEqual(ret, my_ret));
//        }
//    }
    delete chetoMoveBallPtr;
    delete chetoBallPtr;

    if (my_ret < DBL_MAX) {
        RLOGE("getTimeB2Ball: moveBall:0x%08lx, ball:0x%08lx, time:%.15f, my_ret:%.15f",
              moveBall_v, ball_v, time, my_ret);
    }

    return my_ret;
}

HOOK_DEF(double, getTimeB2Line, u_long moveBall_v, double pointStartX, double pointStartY,
         double pointEndX, double pointEndY, double movingTime_v) {
    if (movingTime_v < 0.016) {
        RLOGE("getTimeB2Line: moveBall:0x%08lx, pointStart:(%.15f,%.15f), pointEnd:(%.15f,%.15f), movingTime:%.15f",
              moveBall_v, pointStartX, pointStartY, pointEndX, pointEndY, movingTime_v);
    }
    chetoBkBallPtr chetoMoveBallPtr = new chetoBkBall();
    cheto->mBK->copy2ChetoBkBall(cheto, chetoMoveBallPtr, moveBall_v);
//    safe_read(int, moveBallNum, moveBall_v, cheto->mCGF->mCGD->Ball_number_off);
//    RLOGE("getTimeB2Line: moveBall:0x%08lx[%d], pointStart:(%.15f,%.15f), pointEnd:(%.15f,%.15f), movingTime:%.15f",
//          moveBall_v, moveBallNum, pointStartX, pointStartY, pointEndX, pointEndY, movingTime_v);
    double my_ret = cheto->mCGF->getTimeB2Line_my(chetoMoveBallPtr, pointStartX, pointStartY, pointEndX, pointEndY, movingTime_v);
    //double ret = orig_getTimeB2Line(moveBall_v, pointStartX, pointStartY, pointEndX, pointEndY, movingTime_v);
//    if (!cheto->mCGF->isEqual(ret, my_ret)) {// 理论上要相等，不打印
//        //if (!cheto->mCGF->isEqual(ret, DBL_MAX))
//        {
//            RLOGE("getTimeB2Line:ret:%.15f,my_ret:%.15f,%.15f,%d",
//                  ret, my_ret, ret - my_ret, cheto->mCGF->isEqual(ret, my_ret));
//        }
//    }

    delete chetoMoveBallPtr;
    return my_ret;
}

HOOK_DEF(double, getTimeB2Point, u_long moveBall_v, double pointX, double pointY, double movingTime_v) {
    if (movingTime_v < 0.016) {
        RLOGE("getTimeB2Point: moveBall:0x%08lx, point:(%.15f,%.15f), movingTime:%.15f",
              moveBall_v, pointX, pointY, movingTime_v);
    }
    chetoBkBallPtr chetoMoveBallPtr = new chetoBkBall();
    cheto->mBK->copy2ChetoBkBall(cheto, chetoMoveBallPtr, moveBall_v);
    double my_ret = cheto->mCGF->getTimeB2Point_my(chetoMoveBallPtr, pointX, pointY, movingTime_v);
//    double ret = orig_getTimeB2Point(moveBall_v, pointX, pointY, movingTime_v);
//    if (!cheto->mCGF->isEqual(ret, my_ret)) {// 理论上要相等，不打印
//        //if (!cheto->mCGF->isEqual(ret, DBL_MAX))
//        {
//            RLOGE("getTimeB2Point:ret:%.15f,my_ret:%.15f,%.15f,%d",
//                  ret, my_ret, ret - my_ret, cheto->mCGF->isEqual(ret, my_ret));
//        }
//    }

    delete chetoMoveBallPtr;
    return my_ret;
}

HOOK_DEF(u_long, getBallBallCollision_ballB_time_force, u_long g_BallBallCollision, char **a2, u_long moveBall,u_long ball, double time, double ballV_deltaXY) {
    safe_read(int, moveBallNum, moveBall, cheto->mCGF->mCGD->Ball_number_off);
    safe_read(int, ballNum, ball, cheto->mCGF->mCGD->Ball_number_off);
//    RLOGE("getBallBallCollision_ballB_time_force: moveBall:0x%08lx[%d], ball:0x%08lx[%d], time:%.15f, ballV_deltaXY:%.15f",
//          moveBall, moveBallNum, ball, ballNum, time, ballV_deltaXY);
    u_long ret = orig_getBallBallCollision_ballB_time_force(g_BallBallCollision, a2, moveBall, ball, time, ballV_deltaXY);
    return ret;
}

HOOK_DEF(u_long, getBallLineCollision_angle_time_force_pointA_pointB, u_long g_BallLineCollision, char **a2, u_long moveBall,
         double lineAngle, double lineTime, double ballV_deltaXY, double pointStartX, double pointStartY, double pointEndX, double pointEndY) {
    u_long ret = orig_getBallLineCollision_angle_time_force_pointA_pointB(g_BallLineCollision, a2, moveBall,
                                                                          lineAngle, lineTime, ballV_deltaXY,
                                                                          pointStartX, pointStartY, pointEndX, pointEndY);
//    safe_read(int, moveBallNum, moveBall, cheto->mCGF->mCGD->Ball_number_off);
//    RLOGE("getBallLineCollision_angle_time_force_pointA_pointB: moveBall:0x%08lx[%d], lineAngle:%.15f, lineTime:%.15f, ballV_deltaXY:%.15f, pointStart:(%.15f,%.15f), pointEnd:(%.15f,%.15f)",
//          moveBall, moveBallNum, lineAngle, lineTime, ballV_deltaXY, pointStartX, pointStartY, pointEndX, pointEndY);
    return ret;
}

HOOK_DEF(u_long, getBallPointCollision_point_time_force,u_long g_BallPointCollision, char **a2, u_long moveBall,
         double pointX, double pointY, double time, double ballV_deltaXY) {
    u_long ret = orig_getBallPointCollision_point_time_force(g_BallPointCollision, a2, moveBall, pointX, pointY, time, ballV_deltaXY);
//    safe_read(int, moveBallNum, moveBall, cheto->mCGF->mCGD->Ball_number_off);
//    RLOGE("getBallPointCollision_point_time_force_: moveBall:0x%08lx[%d], point:(%.15f,%.15f), time:%.15f, ballV_deltaXY:%.15f",
//          moveBall, moveBallNum, pointX, pointY, time, ballV_deltaXY);
    return ret;
}

chetoDebugFirstCollision::chetoDebugFirstCollision(chetoDebug *debug) {
    mDebug = debug;
    mCALC = debug->mCALC;
    mCGF = mCALC->mCGF;
}

u_long findFirstCollision_off = 0;
u_long findFirstCollisionBall_timeSliceFraction_off = 0;
u_long getTimeB2Ball_off = 0;
u_long getTimeB2Line_off = 0;
u_long getTimeB2Point_off = 0;
u_long getBallBallCollision_ballB_time_force_off = 0;
u_long getBallLineCollision_angle_time_force_pointA_pointB_off = 0;
u_long getBallPointCollision_point_time_force_off = 0;
void chetoDebugFirstCollision::hook() const {
    if (strstr(mCALC->mCGF->mCGD->soname.c_str(), "-961.so")) {
        //36.4.1
        findFirstCollision_off = 0xF3C314;
        findFirstCollisionBall_timeSliceFraction_off = 0xF3BE90;
        getTimeB2Ball_off = 0xD7D3A0;
        getTimeB2Line_off = 0xD7D498;
        getTimeB2Point_off = 0xD7D618;
        getBallBallCollision_ballB_time_force_off = 0x956B98;
        getBallLineCollision_angle_time_force_pointA_pointB_off = 0x957018;
        getBallPointCollision_point_time_force_off = 0x957308;
    }

    // hook
    u_long sobase = mCALC->mCGF->mCGD->sobase;
    if (findFirstCollision_off) {
        shadowhook_hook_func_addr((void *) (sobase + findFirstCollision_off),
                                  (void *) new_findFirstCollision,
                                  (void **) &orig_findFirstCollision);
    }

    if (findFirstCollisionBall_timeSliceFraction_off) {
        shadowhook_hook_func_addr((void *) (sobase + findFirstCollisionBall_timeSliceFraction_off),
                                  (void *) new_findFirstCollisionBall_timeSliceFraction,
                                  (void **) &orig_findFirstCollisionBall_timeSliceFraction);
    }

    if (getTimeB2Ball_off) {
        shadowhook_hook_func_addr((void *) (sobase + getTimeB2Ball_off),
                                  (void *) new_getTimeB2Ball,
                                  (void **) &orig_getTimeB2Ball);
    }

    if (getTimeB2Line_off) {
        shadowhook_hook_func_addr((void *) (sobase + getTimeB2Line_off),
                                  (void *) new_getTimeB2Line,
                                  (void **) &orig_getTimeB2Line);
    }

    if (getTimeB2Point_off) {
        shadowhook_hook_func_addr((void *) (sobase + getTimeB2Point_off),
                                  (void *) new_getTimeB2Point,
                                  (void **) &orig_getTimeB2Point);
    }

    if (getBallBallCollision_ballB_time_force_off) {
        shadowhook_hook_func_addr((void *) (sobase + getBallBallCollision_ballB_time_force_off),
                                  (void *) new_getBallBallCollision_ballB_time_force,
                                  (void **) &orig_getBallBallCollision_ballB_time_force);
    }

    if (getBallLineCollision_angle_time_force_pointA_pointB_off) {
        shadowhook_hook_func_addr((void *) (sobase + getBallLineCollision_angle_time_force_pointA_pointB_off),
                                  (void *) new_getBallLineCollision_angle_time_force_pointA_pointB,
                                  (void **) &orig_getBallLineCollision_angle_time_force_pointA_pointB);
    }

    if (getBallPointCollision_point_time_force_off) {
        shadowhook_hook_func_addr((void *) (sobase + getBallPointCollision_point_time_force_off),
                                  (void *) new_getBallPointCollision_point_time_force,
                                  (void **) &orig_getBallPointCollision_point_time_force);
    }
} 