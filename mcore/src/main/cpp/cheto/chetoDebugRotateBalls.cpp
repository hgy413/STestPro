#include "chetoDebugRotateBalls.h"
#include "chetoDebug.h"
#include "chetoCalc.h"
#include "chetoGameFunc.h"

HOOK_DEF(bool , rotateBalls_visualRequired, u_long table_v, char **a2, double oneLoopTime, bool isSpin) {
    bool  ret = orig_rotateBalls_visualRequired(table_v, a2, oneLoopTime, isSpin);
//    RLOGE("rotateBalls_visualRequired:ret:%d--table_v:%08x[%08x]--oneLoopTime:%f--isSpin:%d",
//         ret, table_v, cheto->mCGF->table(), oneLoopTime, isSpin);
    return ret;
}

chetoDebugRotateBalls::chetoDebugRotateBalls(chetoDebug *debug) {
    mDebug = debug;
    mCALC = debug->mCALC;
    mCGF = mCALC->mCGF;
}

u_long rotateBalls_visualRequired_off = 0;
void chetoDebugRotateBalls::hook() const {
    // 在这里实现hook逻辑
    if (strstr(mCALC->mCGF->mCGD->soname.c_str(), "-961.so")) {
        //36.4.1
        rotateBalls_visualRequired_off = 0xF3CB78;
    }

    if (rotateBalls_visualRequired_off) {
        shadowhook_hook_func_addr((void *) (mCALC->mCGF->mCGD->sobase + rotateBalls_visualRequired_off),
                                   (void *) new_rotateBalls_visualRequired,
                                   (void **) &orig_rotateBalls_visualRequired);
    }
}
