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

HOOK_DEF(u_long, countByEnumeratingWithState, u_long a1, u_long a2, u_long *result) {
    //u_long ret = orig_countByEnumeratingWithState(a1, a2, a3);
    u_long ret = cheto->mCGF->countByEnumeratingWithState(a1, result);
//    if (cheto->mDebug->mPVR->mIsInProcessVisualsRequired) {
//        RLOGE("countByEnumeratingWithState:ret:%lu-a1:0x%08lx---result[0]:%lu--result[1]:0x%08lx--result[2]:0x%08lx",
//              ret, a1, result[0], result[1], result[2]);
//    }
    return ret;
}

HOOK_DEF(double, time, u_long collision, u_long a2) {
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

HOOK_DEF(void, nodeToParentTransform, Gl_type *Transform_out, u_long node_v, char** a3) {
    if (*(unsigned char *) (node_v + cheto->mCGF->mCGD->_isTransformDirty_off)) {
        orig_nodeToParentTransform(Transform_out, node_v, a3);
    } else {
        cheto->mCGF->nodeToParentTransform(Transform_out, node_v);
    }
}

HOOK_DEF(void, nodeToWorldTransform, Gl_type *Transform, u_long PlaygroundNode, char** a3) {
    cheto->mCGF->nodeToWorldTransform(Transform, PlaygroundNode);
    u_long table_v = cheto->mCGF->table();
    safe_read(u_long, mPlaygroundNode, table_v, cheto->mCGF->mCGD->Table_mPlaygroundNode_off);
    if (mPlaygroundNode == PlaygroundNode) {
//        callstackLogcat(ANDROID_LOG_WARN, "nodeToWorldTransform");
//        RLOGE("nodeToWorldTransform1:PlaygroundNode:0x%08lx[0x%08lx], Transform:[%f--%f--%f--%f--%f--%f]",
//              PlaygroundNode, mPlaygroundNode, Transform[0], Transform[1], Transform[2], Transform[3], Transform[4], Transform[5]);
    }
}

HOOK_DEF(void, convertToWorldSpace, Gl_type *World_positon, u_long PlaygroundNode, char** a3, Gl_type Table_X, Gl_type Table_Y) {
    cheto->mCGF->convertToWorldSpace(World_positon, PlaygroundNode, Table_X, Table_Y);
    u_long table_v = cheto->mCGF->table();
    safe_read(u_long, mPlaygroundNode, table_v, cheto->mCGF->mCGD->Table_mPlaygroundNode_off);
//    if (mPlaygroundNode == PlaygroundNode) {
//        RLOGE("convertToWorldSpace:PlaygroundNode:0x%08lx[0x%08lx], World_positon:[%f--%f], Table_X:%f, Table_Y:%f",
//              PlaygroundNode, mPlaygroundNode, World_positon[0], World_positon[1], Table_X, Table_Y);
//    }
}

HOOK_DEF(void, ballPositionInPoints, Gl_type *World_positon, u_long table_v, char** a3, u_long ball) {
    cheto->mCGF->cc_ballPositionInPoints(World_positon, table_v, ball);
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
u_long nodeToParentTransform_off = 0;
u_long nodeToWorldTransform_off = 0;
u_long convertToWorldSpace_off = 0;
u_long ballPositionInPoints_off = 0;
void chetoDebugProcessVisualsRequired::hook() const {
    if (strstr(mCALC->mCGF->mCGD->soname.c_str(), "-949.so")) {
        //36.3.4
        process_visualsRequired_off = 0xF31FB8;
        countByEnumeratingWithState_off = 0x11af0b4;
        time_off = 0x950ee8;
        objectAtIndex_off = 0x11ae518;
        isMoving_off = 0x90a310;
        isMovingOrSpinning_off = 0x90a340;
        //nodeToParentTransform_off = 0x12984e0;
        // 如果要测试坐标系，就得把 chetoGameFunc::nodeToParentTransform中注释函数打开
//        nodeToWorldTransform_off = 0x12988f4;
//        convertToWorldSpace_off = 0x1298c50;
        ballPositionInPoints_off = 0xf35820;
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

    if (nodeToParentTransform_off) {
        shadowhook_hook_func_addr((void *) (sobase + nodeToParentTransform_off),
                                  (void *) new_nodeToParentTransform,
                                  (void **) &orig_nodeToParentTransform);
    }

    if (nodeToWorldTransform_off) {
        shadowhook_hook_func_addr((void *) (sobase + nodeToWorldTransform_off),
                                  (void *) new_nodeToWorldTransform,
                                  (void **) &orig_nodeToWorldTransform);
    }

    if (convertToWorldSpace_off) {
        shadowhook_hook_func_addr((void *) (sobase + convertToWorldSpace_off),
                                  (void *) new_convertToWorldSpace,
                                  (void **) &orig_convertToWorldSpace);
    }

    if (ballPositionInPoints_off) {
        shadowhook_hook_func_addr((void *) (sobase + ballPositionInPoints_off),
                                  (void *) new_ballPositionInPoints,
                                  (void **) &orig_ballPositionInPoints);
    }
}
