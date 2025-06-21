#include "chetoDebugProcessVisualsRequired.h"
#include "chetoCalc.h"
#include "chetoDebug.h"

// 对应calc_oneloop
HOOK_DEF(bool, process_visualsRequired, u_long table, double oneLoopTime, bool isSpin) {
    // 设置标志位，表示正在执行process_visualsRequired
    cheto->mDebug->mPVR->mIsInProcessVisualsRequired = true;
    
    u_long table_v = cheto->mCGF->table();
    //RLOGE("process_visualsRequired:table:%08x[%08x], oneLoopTime:%f, isSpin:%d", table, table_v, oneLoopTime, isSpin);
    bool ret = orig_process_visualsRequired(table, oneLoopTime, isSpin);
    //RLOGE("process_visualsRequired ret:%d", ret);
    
    // 清除标志位
    cheto->mDebug->mPVR->mIsInProcessVisualsRequired = false;
    
    return ret;// 返回true表示继续循环，返回false表示结束计算
}


chetoDebugProcessVisualsRequired::chetoDebugProcessVisualsRequired(chetoDebug *debug) {
    mDebug = debug;
    mCALC = debug->mCALC;
}

u_long process_visualsRequired_off = 0;
void chetoDebugProcessVisualsRequired::hook() {
    if (strstr(mCALC->mCGF->mCGD->soname.c_str(), "-949.so")) {
        //36.3.4
        process_visualsRequired_off = 0xF31FB8;
    }

    // hook
    u_long sobase = mCALC->mCGF->mCGD->sobase;
    if (process_visualsRequired_off) {
        shadowhook_hook_func_addr((void *) (sobase + process_visualsRequired_off),
                                  (void *) new_process_visualsRequired,
                                  (void **) &orig_process_visualsRequired);
    }
}