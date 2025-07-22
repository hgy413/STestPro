#include "chetoDebugProcessVisualsRequired.h"
#include "chetoCalc.h"
#include "chetoDebug.h"
#include "chetoGameFunc.h"
#include "mystack.h"

// 对应calc_oneloop
HOOK_DEF(bool, process_visualsRequired, u_long table, char** a2, double oneLoopTime, bool isSpin) {
    // 设置标志位，表示正在执行process_visualsRequired
    cheto->mDebug->mPVR->mIsInProcessVisualsRequired = true;
// 只能在balls_v不为空时才能getClassFunc
//    u_long fun_addr = cheto->mCGF->getClassFunc(cheto->mCGF->balls(), cheto->mCGF->mCGD->sobase + 0x259B188);
//    RLOGE("countByEnumeratingWithState_off:%p[%s]", fun_addr - cheto->mCGF->mCGD->sobase, (char *) (*(u_long *) (cheto->mCGF->mCGD->sobase + 0x259B188)));
//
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

    bool ret = orig_process_visualsRequired(table, a2, oneLoopTime, isSpin);
    //RLOGE("process_visualsRequired ret:%d", ret);
    
    // 清除标志位
    cheto->mDebug->mPVR->mIsInProcessVisualsRequired = false;
    
    return ret;// 返回true表示继续循环，返回false表示结束计算
}




HOOK_DEF(u_long, countByEnumeratingWithState, u_long a1, char** a2, u_long *result) {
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

HOOK_DEF(u_long, objectAtIndex, u_long a1, char** a2, u_long index) {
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




chetoDebugProcessVisualsRequired::chetoDebugProcessVisualsRequired(chetoDebug *debug) {
    mDebug = debug;
    mCALC = debug->mCALC;
    mCGF = mCALC->mCGF;
}

u_long process_visualsRequired_off = 0;
u_long countByEnumeratingWithState_off = 0;
u_long time_off = 0;
u_long objectAtIndex_off = 0;
u_long isMoving_off = 0;
u_long isMovingOrSpinning_off = 0;

void chetoDebugProcessVisualsRequired::hook() const {
    if (strstr(mCALC->mCGF->mCGD->soname.c_str(), "-961.so")) {
        //36.4.1
        process_visualsRequired_off = 0xf3ce48;
        countByEnumeratingWithState_off = 0x11b6fe4;
        time_off = 0x956948;
        objectAtIndex_off = 0x11b6448;
        isMoving_off = 0x90f470;
        isMovingOrSpinning_off = 0x90f4a0;
    }

    // hook
    u_long sobase = mCALC->mCGF->mCGD->sobase;
    if (process_visualsRequired_off) {
        shadowhook_hook_func_addr((void *) (sobase + process_visualsRequired_off),
                                  (void *) new_process_visualsRequired,
                                  (void **) &orig_process_visualsRequired);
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



}
