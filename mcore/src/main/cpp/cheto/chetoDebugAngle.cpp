#include "chetoDebugAngle.h"
#include "chetoCalc.h"
#include "chetoDebug.h"
#include "chetoGameFunc.h"
#include "mystack.h"

HOOK_DEF(double, fixControlsAngle, u_long table_v, char** a2, double angle) {
    double ret = orig_fixControlsAngle(table_v, a2, angle);
    double my_ret = cheto->mCGF->fixControlsAngle(angle);
    if (!cheto->mCGF->isEqual(ret, my_ret)) {// 理论上要相等，不打印
        safe_read(double , unk_1A43BF0, cheto->mCGF->mCGD->sobase, 0x1A43BF0);
        RLOGE("fixControlsAngle:ret:%.15f,my_ret:%.15f,%.15f,%d, unk_1A43BF0:%.15f",
              ret, my_ret, ret - my_ret, cheto->mCGF->isEqual(ret, my_ret), unk_1A43BF0);
    }
    return ret;
}

HOOK_DEF(double, truncateValue,  double value) {
    double ret = orig_truncateValue(value);
    double my_ret = cheto->mCGF->truncateValue(value);
    if (!cheto->mCGF->isEqual(ret, my_ret)) {// 理论上要相等，不打印
        RLOGE("truncateValue:value:%.15f,ret:%.15f,my_ret:%.15f,%.15f,%d",
              value, ret, my_ret, ret - my_ret, cheto->mCGF->isEqual(ret, my_ret));
    }
    return ret;
}

HOOK_DEF(double, getAngle, u_long soccerControls_v, char** a2) {
    double ret = orig_getAngle(soccerControls_v, a2);
    double my_ret = cheto->mCGF->getAngle();
    if (!cheto->mCGF->isEqual(ret, my_ret)) {// 理论上要相等，不打印
        RLOGE("getAngle:ret:%.15f,my_ret:%.15f,%.15f,%d",
              ret, my_ret, ret - my_ret, cheto->mCGF->isEqual(ret, my_ret));
    }
    return ret; // 如果这里改值，会锁死拉杆方向
}

HOOK_DEF(double, getControlsAngle, u_long gameManager_v, char** a2) {
    double ret = orig_getControlsAngle(gameManager_v, a2);
    double my_ret = cheto->mCGF->getControlsAngle();
   if (!cheto->mCGF->isEqual(ret, my_ret)) {// 理论上要相等，不打印
        RLOGE("getControlsAngle:ret:%.15f,my_ret:%.15f,%.15f,%d",
              ret, my_ret, ret - my_ret, cheto->mCGF->isEqual(ret, my_ret));
    }
    return ret; // 如果这里改值，不会锁死拉杆方向，但放开后，一定会向着改的值方向移动
}

chetoDebugAngle::chetoDebugAngle(chetoDebug *debug) {
    mDebug = debug;
    mCALC = debug->mCALC;
    mCGF = mCALC->mCGF;
}

u_long fixControlsAngle_off = 0;
u_long truncateValue_off = 0;
u_long getAngle_off = 0;
u_long getControlsAngle_off = 0;
void chetoDebugAngle::hook() const {
    if (strstr(mCALC->mCGF->mCGD->soname.c_str(), "-949.so")) {
        //36.3.4
        fixControlsAngle_off = 0xf2e400;
        truncateValue_off = 0xD754C8;
        getAngle_off = 0xe9a59c;
        getControlsAngle_off = 0xa2730c;
    }

    // hook
    u_long sobase = mCALC->mCGF->mCGD->sobase;
    if (fixControlsAngle_off) {
        shadowhook_hook_func_addr((void *) (sobase + fixControlsAngle_off),
                                  (void *) new_fixControlsAngle,
                                  (void **) &orig_fixControlsAngle);
    }

    if (truncateValue_off) {
        shadowhook_hook_func_addr((void *) (sobase + truncateValue_off),
                                  (void *) new_truncateValue,
                                  (void **) &orig_truncateValue);
    }

    if (getAngle_off) {
        shadowhook_hook_func_addr((void *) (sobase + getAngle_off),
                                  (void *) new_getAngle,
                                  (void **) &orig_getAngle);
    }

    if (getControlsAngle_off) {
        shadowhook_hook_func_addr((void *) (sobase + getControlsAngle_off),
                                  (void *) new_getControlsAngle,
                                  (void **) &orig_getControlsAngle);
    }
}
