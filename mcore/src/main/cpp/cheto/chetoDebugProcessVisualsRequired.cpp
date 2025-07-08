#include "chetoDebugProcessVisualsRequired.h"
#include "chetoCalc.h"
#include "chetoDebug.h"
#include "chetoGameFunc.h"
#include "mystack.h"

// 对应calc_oneloop
HOOK_DEF(bool, process_visualsRequired, u_long table, double oneLoopTime, bool isSpin) {
    // 设置标志位，表示正在执行process_visualsRequired
    cheto->mDebug->mPVR->mIsInProcessVisualsRequired = true;
    
    u_long table_v = cheto->mCGF->table();
    //RLOGE("process_visualsRequired:table:%08x[%08x], oneLoopTime:%f, isSpin:%d", table, table_v, oneLoopTime, isSpin);
    // process_visualsRequired 在 takeActualShot_angle_spin_playSound之后调用,这时已经释放，
    // 所以mSelectedBall会为null，你只能通过遍历打印velocity，你会发现第一次进来时，process_visualsRequired 和 takeActualShot_angle_spin_playSound设置的velocity相同
//    chetoGameFunc* CGF = cheto->mCGF;
//    u_long balls_v = CGF->balls();
//    u_long v20[16] = {0};
//    u_long count = CGF->countByEnumeratingWithState(balls_v, v20);
//    if (count) {
//        do {
//            for (int i = 0; i < count; ++i) {
//                safe_read(u_long, ball, v20[1], sizeof(u_long) * i);
//                if (!isValidPtr(ball)) {
//                    return false;
//                }
//                safe_read(double, velocityX, ball, cheto->mCGF->mCGD->Ball_velocity_off);
//                safe_read(double, velocityY, ball, cheto->mCGF->mCGD->Ball_velocity_off + 8);
//                if (velocityX != 0 || velocityY != 0) {
//                    RLOGE("process_visualsRequired:ball:%08x, velocity:{%f--%f}", ball, velocityX, velocityY);
//                }
//            }
//            count = CGF->countByEnumeratingWithState(balls_v, v20);
//        } while (count);
//    }

    bool ret = orig_process_visualsRequired(table, oneLoopTime, isSpin);
    //RLOGE("process_visualsRequired ret:%d", ret);
    
    // 清除标志位
    cheto->mDebug->mPVR->mIsInProcessVisualsRequired = false;
    
    return ret;// 返回true表示继续循环，返回false表示结束计算
}

HOOK_DEF(u_long, findFirstCollision, u_long table_v, char**a2, double oneLoopTime) {
    //RLOGE("findFirstCollision:table_v:%08x, oneLoopTime:%f", table_v, oneLoopTime);
    u_long ret = orig_findFirstCollision(table_v, a2, oneLoopTime);
    return ret;
}


HOOK_DEF(u_long , findFirstCollisionBall_timeSliceFraction, u_long table_v, char** a2, u_long ball,double remainTime) {
    //RLOGE("findFirstCollisionBall_timeSliceFraction:table_v:%08x, ball:%08x, remainTime:%f", table_v, ball, remainTime);
    u_long ret = orig_findFirstCollisionBall_timeSliceFraction(table_v, a2, ball, remainTime);
    return ret;
}


HOOK_DEF(u_long, countByEnumeratingWithState, u_long a1, u_long a2, u_long *result) {
    //u_long ret = orig_countByEnumeratingWithState(a1, a2, a3);
    u_long ret = cheto->mCGF->countByEnumeratingWithState(a1, result);
//    if (cheto->mDebug->mPVR->mIsInProcessVisualsRequired) {
//        RLOGE("countByEnumeratingWithState:ret:%lu-a1:0x%08lx---result[0]:%lu--result[1]:0x%08lx--result[2]:0x%08lx",
//              ret, a1, result[0], result[1], result[2]);
//    }
    return ret;
}

HOOK_DEF(double, time, u_long collision, char** a2) {
    double ret = cheto->mCGF->cc_time(collision);
//    if (cheto->mDebug->mPVR->mIsInProcessVisualsRequired) {
//        RLOGE("time:collision:0x%08lx, ret:%f", collision, ret);
//    }
    return ret;
}

HOOK_DEF(u_long, objectAtIndex, u_long a1, u_long a2, int index) {
    //u_long ret = orig_objectAtIndex(a1, a2, index);
    u_long ret = cheto->mCGF->cc_objectAtIndex(a1, index);
//    if (cheto->mDebug->mPVR->mIsInProcessVisualsRequired) {
//        RLOGE("objectAtIndex:ret:0x%08lx-a1:0x%08lx--index:%d", ret, a1, index);
//    }
    return ret;
}

HOOK_DEF(bool, isMoving, u_long a1, char** a2) {
    //u_long ret = orig_isMoving(a1, a2);
    bool ret = cheto->mCGF->cc_isMoving(a1);
//    if (cheto->mDebug->mPVR->mIsInProcessVisualsRequired) {
//        RLOGE("isMoving:ball:0x%08lx[%s], ret:%d", a1, *a2, ret);
//    }
    return ret;
}

HOOK_DEF(bool, isMovingOrSpinning, u_long a1, char** a2) {
    //u_long ret = orig_isMovingOrSpinning(a1, a2);
    bool ret = cheto->mCGF->cc_isMovingOrSpinning(a1);
//    if (cheto->mDebug->mPVR->mIsInProcessVisualsRequired) {
//        RLOGE("isMovingOrSpinning:ball:0x%08lx[%s], ret:%d", a1, *a2, ret);
//    }
    return ret;
}

HOOK_DEF(double, getTimeB2Ball, u_long moveBall_v, u_long ball_v, double time) {
    double ret = orig_getTimeB2Ball(moveBall_v, ball_v, time);
    chetoBkBallPtr chetoMoveBallPtr = new chetoBkBall();
    chetoBkBallPtr chetoBallPtr = new chetoBkBall();
    cheto->mBK->copy2ChetoBkBall(cheto, chetoMoveBallPtr, moveBall_v);
    cheto->mBK->copy2ChetoBkBall(cheto, chetoBallPtr, ball_v);
    double my_ret = cheto->mCGF->getTimeB2Ball_my(chetoMoveBallPtr, chetoBallPtr, time);
    if (!cheto->mCGF->isEqual(ret, my_ret))
    {// 理论上要相等，不打印
        //if (!cheto->mCGF->isEqual(ret, DBL_MAX))
        {
            RLOGE("getTimeB2Ball:ret:%.15f,my_ret:%.15f,%.15f,%d",
                  ret, my_ret, ret - my_ret, cheto->mCGF->isEqual(ret, my_ret));
        }
    }
    delete chetoMoveBallPtr;
    delete chetoBallPtr;

    return ret;
}

HOOK_DEF(u_long, getBallBallCollision_ballB_time_force, u_long g_BallBallCollision, char **a2, u_long moveBall,u_long ball, double time, double ballV_deltaXY) {
    safe_read(int, moveBallNum, moveBall, cheto->mCGF->mCGD->Ball_number_off);
    safe_read(int, ballNum, ball, cheto->mCGF->mCGD->Ball_number_off);
    RLOGE("getBallBallCollision_ballB_time_force:g_BallBallCollision:0x%08lx, moveBall:0x%08lx[%d], ball:0x%08lx[%d], time:%.15f, ballV_deltaXY:%.15f",
          g_BallBallCollision, moveBall, moveBallNum, ball, ballNum, time, ballV_deltaXY);
    u_long ret = orig_getBallBallCollision_ballB_time_force(g_BallBallCollision, a2, moveBall, ball, time, ballV_deltaXY);
    return ret;
}

chetoDebugProcessVisualsRequired::chetoDebugProcessVisualsRequired(chetoDebug *debug) {
    mDebug = debug;
    mCALC = debug->mCALC;
    mCGF = mCALC->mCGF;
}

u_long process_visualsRequired_off = 0;
u_long findFirstCollision_off = 0;
u_long findFirstCollisionBall_timeSliceFraction_off = 0;
u_long countByEnumeratingWithState_off = 0;
u_long time_off = 0;
u_long objectAtIndex_off = 0;
u_long isMoving_off = 0;
u_long isMovingOrSpinning_off = 0;
u_long getTimeB2Ball_off = 0;
u_long getBallBallCollision_ballB_time_force_off = 0;

void chetoDebugProcessVisualsRequired::hook() const {
    if (strstr(mCALC->mCGF->mCGD->soname.c_str(), "-949.so")) {
        //36.3.4
        process_visualsRequired_off = 0xF31FB8;
        findFirstCollision_off = 0xF31484;
        findFirstCollisionBall_timeSliceFraction_off = 0xF31000;
        countByEnumeratingWithState_off = 0x11af0b4;
        time_off = 0x950ee8;
        objectAtIndex_off = 0x11ae518;
        isMoving_off = 0x90a310;
        isMovingOrSpinning_off = 0x90a340;
        getTimeB2Ball_off = 0xD748A0;
        getBallBallCollision_ballB_time_force_off = 0x951138;
    }

    // hook
    u_long sobase = mCALC->mCGF->mCGD->sobase;
    if (process_visualsRequired_off) {
        shadowhook_hook_func_addr((void *) (sobase + process_visualsRequired_off),
                                  (void *) new_process_visualsRequired,
                                  (void **) &orig_process_visualsRequired);
    }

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

    if (countByEnumeratingWithState_off) {
        shadowhook_hook_func_addr((void *) (sobase + countByEnumeratingWithState_off),
                                  (void *) new_countByEnumeratingWithState,
                                  (void **) &orig_countByEnumeratingWithState);
    }

    if (time_off) {
        shadowhook_hook_func_addr((void *) (sobase + time_off),
                                  (void *) new_time,
                                  (void **) &orig_time);
    }

    if (objectAtIndex_off) {
        shadowhook_hook_func_addr((void *) (sobase + objectAtIndex_off),
                                  (void *) new_objectAtIndex,
                                  (void **) &orig_objectAtIndex);
    }

    if (isMoving_off) {
        shadowhook_hook_func_addr((void *) (sobase + isMoving_off),
                                  (void *) new_isMoving,
                                  (void **) &orig_isMoving);
    }

    if (isMovingOrSpinning_off) {
        shadowhook_hook_func_addr((void *) (sobase + isMovingOrSpinning_off),
                                  (void *) new_isMovingOrSpinning,
                                  (void **) &orig_isMovingOrSpinning);
    }

    if (getTimeB2Ball_off) {
        shadowhook_hook_func_addr((void *) (sobase + getTimeB2Ball_off),
                                  (void *) new_getTimeB2Ball,
                                  (void **) &orig_getTimeB2Ball);
    }

    if (getBallBallCollision_ballB_time_force_off) {
        shadowhook_hook_func_addr((void *) (sobase + getBallBallCollision_ballB_time_force_off),
                                  (void *) new_getBallBallCollision_ballB_time_force,
                                  (void **) &orig_getBallBallCollision_ballB_time_force);
    }

}
