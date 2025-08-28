#include "chetoDebugProcessVisualsRequired.h"
#include "chetoCalc.h"
#include "chetoDebug.h"
#include "chetoGameFunc.h"
#include "mystack.h"

// 对应calc_oneloop
HOOK_DEF(bool, process_visualsRequired, u_long table,  char** a2, double oneLoopTime, bool isSpin) {
    // 设置标志位，表示正在执行process_visualsRequired
    cheto->mDebug->mPVR->mIsInProcessVisualsRequired = true;
// 只能在balls_v不为空时才能getClassFunc
//    u_long fun_addr = cheto->mCGF->getClassFunc(cheto->mCGF->balls(), cheto->mCGF->mCGD->sobase + 0x259B188);
//    RLOGE("countByEnumeratingWithState_off:%p[%s]", fun_addr - cheto->mCGF->mCGD->sobase, (char *) (*(u_long *) (cheto->mCGF->mCGD->sobase + 0x259B188)));
//
    u_long my_table = cheto->mCGF->table();
    // process_visualsRequired 在 takeActualShot_angle_spin_playSound之后调用,这时已经释放，
    // 所以mSelectedBall会为null，你只能通过遍历打印velocity，你会发现第一次进来时，process_visualsRequired 和 takeActualShot_angle_spin_playSound设置的velocity相同

    // 测试：每场table只打印一次，只在我方出手时进入，我方可能先出手，也可能后出手
    // 在这时初始化mBK的加速度，这样就能保证和游戏的balls起始相同
    if (cheto->mDebug->mPVR->mCurrentTable_v != table //仅table变化时打印一次，不再无限打印
    && cheto->mCuePty->mIsMyPlayTurn) {  // 限制为我方击球时才开始打印，我方可能后击球
        cheto->mDebug->mPVR->mCurrentTable_v = table;
        RLOGE("process_visualsRequired mCurrentTable_v:%08x, my_table:%08x", cheto->mDebug->mPVR->mCurrentTable_v, my_table);
        chetoGameFunc *mCGF = cheto->mCGF;
        chetoGameData *mCGD = mCGF->mCGD;
        safe_read(u_long, selectedBall, table, mCGD->Table_mSelectedBall_off);
        safe_read(u_long, my_selectedBall, my_table, mCGD->Table_mSelectedBall_off);
        if (selectedBall != 0 || my_selectedBall != 0) {
            safe_read(int, selectedBallNumber, selectedBall, mCGD->Ball_number_off);
            safe_read(int, my_selectedBallNumber, my_selectedBall,mCGD->Ball_number_off);
            int teamType = mCGF->getTeamType(selectedBall);  // 0表示我方球
            int my_teamType = mCGF->getTeamType(my_selectedBall);  // 0表示我方球
            RLOGE("process_visualsRequired, selectedBall[%d]:%p[%s][%d], my_selectedBall[%d]:%p[%s][%d]",
                  selectedBallNumber, selectedBall, teamType == 0 ? "our" : "opponent", teamType,
                  my_selectedBallNumber, my_selectedBall, my_teamType == 0 ? "our" : "opponent", my_teamType);
        } else {
            RLOGE("process_visualsRequired, selectedBall:%p, my_selectedBall:%p", selectedBall, my_selectedBall);
        }

        if (cheto->mCuePty->mIsMyPlayTurn) {
            //  设置初始加速度，
            chetoBkBallPtr  selectedPtr = cheto->mBK->objectAtNumber(cheto->mCuePty->mSelectedBallNumber);
            if (selectedPtr != nullptr && selectedPtr->mVelocity[0] == 0.0 && selectedPtr->mVelocity[1] == 0.0) {
                // 只在静止时设置
                selectedPtr->setBallVelocity( cheto->mCuePty->mStartVelocity);
                RLOGE("process_visualsRequired set selectedPtr velocity:[%f, %f]",selectedPtr->mVelocity[0], selectedPtr->mVelocity[1]);
            }
            cheto->mDebug->printCmpOsTable("process_visualsRequired-printCmpOsTable", table, cheto->mBK);
        }

        if (table != my_table) {
            RLOGE("process_visualsRequired table not match: table:%08x, my_table:%08x", table, my_table);
            cheto->mDebug->printCmpTable("process_visualsRequired", table, my_table);
        }
    }

//    cheto->mBK->copyBalls(cheto,  table); // 同步一次
//  process_visualsRequired_my 要放上面调
//    bool ret_my = cheto->mCGF->process_visualsRequired_my(cheto->mBK,  table, oneLoopTime, isSpin);
    bool ret = cheto->mCGF->cc_process_visualsRequired(table, oneLoopTime, isSpin);
//    if (ret != ret_my) {
//        RLOGE("process_visualsRequired ret not match: ret:%d, ret_my:%d", ret, ret_my);
//    }
//    cheto->mDebug->printCmpOsTable("process_visualsRequire-aft", table, cheto->mBK);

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
