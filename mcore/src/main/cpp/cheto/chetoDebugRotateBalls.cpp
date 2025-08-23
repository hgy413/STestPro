#include "chetoDebugRotateBalls.h"
#include "chetoDebug.h"
#include "chetoCalc.h"
#include "chetoGameFunc.h"

HOOK_DEF(bool , rotateBalls_visualRequired, u_long table_v, char **a2, double oneLoopTime, bool isSpin) {
    bool  ret = cheto->mCGF->cc_rotateBalls_visualRequired(table_v, oneLoopTime, isSpin);
    if (oneLoopTime != 0.016000) {
        RLOGE("rotateBalls_visualRequired:ret:%d--table_v:%08x[%08x]--oneLoopTime:%f--isSpin:%d",
              ret, table_v, cheto->mCGF->table(), oneLoopTime, isSpin);
    }
    return ret;
}

HOOK_DEF(double , frictionFactor, u_long soccerTableSettings_v, char** a2) {
    double ret = orig_frictionFactor(soccerTableSettings_v, nullptr);
    double my_ret = cheto->mCGF->frictionFactor();
    if (!cheto->mCGF->isEqual(ret, my_ret)) {
        // 打印为1.000000000000000
        RLOGE("frictionFactor:soccerTableSettings_v:%lx, ret:%.15f, my_ret:%.15f", soccerTableSettings_v, ret, my_ret);
    }
    return ret;
}

HOOK_DEF(double, friction, u_long baseSoccerBallSettings_v, char** a2) {
    double ret = orig_friction(baseSoccerBallSettings_v, nullptr);
    double my_ret = cheto->mCGF->friction(baseSoccerBallSettings_v);
    if (!cheto->mCGF->isEqual(ret, my_ret)) {
        // 打印为0.039999999105930 或 0.070000000298023
        RLOGE("friction:baseSoccerBallSettings_v:%lx, ret:%.15f, my_ret:%.15f", baseSoccerBallSettings_v, ret, my_ret);
    }
    return ret;
}

HOOK_DEF(void, handleRotate, u_long ball_v, double oneLoopTime, double frictionFactor) {
    cheto->mCGF->cc_handleRotate(ball_v, oneLoopTime, frictionFactor);
    // 固定 oneLoopTime:0.016000--frictionFactor:1.000000
    if (oneLoopTime != 0.016000 || !cheto->mCGF->isEqual(frictionFactor, 1.0)) {
        RLOGE("handleRotate:ball_v:%08x--oneLoopTime:%f--frictionFactor:%f",
              ball_v, oneLoopTime, frictionFactor);
    }
}

chetoDebugRotateBalls::chetoDebugRotateBalls(chetoDebug *debug) {
    mDebug = debug;
    mCALC = debug->mCALC;
    mCGF = mCALC->mCGF;
}

u_long rotateBalls_visualRequired_off = 0;
u_long frictionFactor_off = 0;
u_long friction_off = 0;
u_long handleRotate_off = 0;
void chetoDebugRotateBalls::hook() const {
    // 在这里实现hook逻辑
    if (strstr(mCALC->mCGF->mCGD->soname.c_str(), "-961.so")) {
        //36.4.1
        rotateBalls_visualRequired_off = 0xF3CB78;
        frictionFactor_off = 0xED5990;
        friction_off = 0xed0e8c;
        handleRotate_off = 0xD7DD08;
    }

    if (rotateBalls_visualRequired_off) {
        shadowhook_hook_func_addr((void *) (mCALC->mCGF->mCGD->sobase + rotateBalls_visualRequired_off),
                                   (void *) new_rotateBalls_visualRequired,
                                   (void **) &orig_rotateBalls_visualRequired);
    }

    if (frictionFactor_off) {
        shadowhook_hook_func_addr((void *) (mCALC->mCGF->mCGD->sobase + frictionFactor_off),
                                   (void *) new_frictionFactor,
                                   (void **) &orig_frictionFactor);
    }

    if (friction_off) {
        shadowhook_hook_func_addr((void *) (mCALC->mCGF->mCGD->sobase + friction_off),
                                   (void *) new_friction,
                                   (void **) &orig_friction);
    }

    if (handleRotate_off) {
        shadowhook_hook_func_addr((void *) (mCALC->mCGF->mCGD->sobase + handleRotate_off),
                                   (void *) new_handleRotate,
                                   (void **) &orig_handleRotate);
    }
}
