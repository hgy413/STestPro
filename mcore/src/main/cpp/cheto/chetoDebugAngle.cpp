#include "chetoDebugAngle.h"
#include "chetoCalc.h"
#include "chetoDebug.h"
#include "chetoGameFunc.h"
#include "mystack.h"

HOOK_DEF(double, fixControlsAngle, u_long table_v, char** a2, double angle) {
    double ret = orig_fixControlsAngle(table_v, a2, angle);
    double my_ret = cheto->mCGF->fixControlsAngle(angle);
    if (!cheto->mCGF->isEqual(ret, my_ret)) {// 理论上要相等，不打印
        RLOGE("fixControlsAngle:ret:%.15f,my_ret:%.15f,%.15f,%d",
              ret, my_ret, ret - my_ret, cheto->mCGF->isEqual(ret, my_ret));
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

HOOK_DEF(double, getPower, u_long soccerControls_v, char** a2) {
    double ret = orig_getPower(soccerControls_v, a2);
    double my_ret = cheto->mCGF->getPower();
    if (!cheto->mCGF->isEqual(ret, my_ret))
    {// 理论上要相等，不打印
        RLOGE("getPower:ret:%.15f,my_ret:%.15f,%.15f,%d",
              ret, my_ret, ret - my_ret, cheto->mCGF->isEqual(ret, my_ret));
    }

    return ret;  // 如果这里改值，效果上看不出，但放开后，力量一定是满的
}

HOOK_DEF(bool, hasEnoughPower, u_long soccerControls_v) {
    bool ret = orig_hasEnoughPower(soccerControls_v);
    bool my_ret = cheto->mCGF->hasEnoughPower();
    if (ret != my_ret) {
        RLOGE("hasEnoughPower:ret:%d,my_ret:%d,", ret, my_ret);
    }
    return ret;
}

// 对手击球时，并不会走这个函数
HOOK_DEF(double, getControlsAngle, u_long gameManager_v, char** a2) {
    double ret = orig_getControlsAngle(gameManager_v, a2);
    double my_ret = cheto->mCGF->getControlsAngle();
   if (!cheto->mCGF->isEqual(ret, my_ret)) {// 理论上要相等，不打印
        RLOGE("getControlsAngle:ret:%.15f,my_ret:%.15f,%.15f,%d",
              ret, my_ret, ret - my_ret, cheto->mCGF->isEqual(ret, my_ret));
    }
    return ret; // 如果这里改值，不会锁死拉杆方向，但放开后，一定会向着改的值方向移动
}

HOOK_DEF(double, getControlsPower, u_long gameManager_v, char** a2) {
    double ret = orig_getControlsPower(gameManager_v, a2);
    double my_ret = cheto->mCGF->getControlsPower();
    if (!cheto->mCGF->isEqual(ret, my_ret)) {// 理论上要相等，不打印
        RLOGE("getControlsPower:ret:%.15f,my_ret:%.15f,%.15f,%d",
              ret, my_ret, ret - my_ret, cheto->mCGF->isEqual(ret, my_ret));
    }
    return ret; // 如果这里改值，效果上看不出，但放开后，力量一定是满的
}

HOOK_DEF(void, takeActualShot_angle_spin_playSound, u_long table_v, char **a2, double power,
         double angle, double spin0, double spin1, bool isPlaySound) {
//    RLOGE("takeActualShot_angle_spin_playSound:table_v:%08x, power:%f, angle:%f, spin:{%f--%f}, isPlaySound:%d",
//          table_v, power, angle, spin0, spin1, isPlaySound);

    orig_takeActualShot_angle_spin_playSound(table_v, a2, power, angle, spin0, spin1, isPlaySound);

    u_long mSelectedBall = cheto->mCGF->selectedBall();
    int teamType = cheto->mCGF->getTeamType(mSelectedBall);
    if (0 == teamType) {
        //只有我方击球才分析
        // 打印来看，这里velocity有值了
        safe_read(double, velocityX, mSelectedBall, cheto->mCGF->mCGD->Ball_velocity_off);
        safe_read(double, velocityY, mSelectedBall, cheto->mCGF->mCGD->Ball_velocity_off + 8);
        safe_read(double, spinX, mSelectedBall, cheto->mCGF->mCGD->Ball_spin_off);
        safe_read(double, spinY, mSelectedBall, cheto->mCGF->mCGD->Ball_spin_off + 8);
        safe_read(double, spinZ, mSelectedBall, cheto->mCGF->mCGD->Ball_spin_off + 16);
        // 强制更新一次
        cheto->mCuePty->update(cheto, cheto->mCGF);
        if (!cheto->mCGF->isEqual(power, cheto->mCuePty->mPower)) {
            RLOGE("takeActualShot_angle_spin_playSound:power:%.15f,mPower:%.15f,%.15f,%d",
                  power, cheto->mCuePty->mPower, power - cheto->mCuePty->mPower,
                  cheto->mCGF->isEqual(power, cheto->mCuePty->mPower));
        }

        if (!cheto->mCGF->isEqual(angle, cheto->mCuePty->mAngle)) {
            RLOGE("takeActualShot_angle_spin_playSound:angle:%.15f,mAngle:%.15f,%.15f,%d",
                  angle, cheto->mCuePty->mAngle, angle - cheto->mCuePty->mAngle,
                  cheto->mCGF->isEqual(angle, cheto->mCuePty->mAngle));
        }

        if (!cheto->mCGF->isEqual(velocityX, cheto->mCuePty->mStartVelocity[0])) {
            RLOGE("takeActualShot_angle_spin_playSound:velocityX:%.15f,mStartVelocity[0]:%.15f,%.15f,%d",
                  velocityX, cheto->mCuePty->mStartVelocity[0], velocityX - cheto->mCuePty->mStartVelocity[0],
                  cheto->mCGF->isEqual(velocityX, cheto->mCuePty->mStartVelocity[0]));
        }
        if (!cheto->mCGF->isEqual(velocityY, cheto->mCuePty->mStartVelocity[1])) {
            RLOGE("takeActualShot_angle_spin_playSound:velocityY:%.15f,mStartVelocity[1]:%.15f,%.15f,%d",
                  velocityY, cheto->mCuePty->mStartVelocity[1], velocityY - cheto->mCuePty->mStartVelocity[1],
                  cheto->mCGF->isEqual(velocityY, cheto->mCuePty->mStartVelocity[1]));
        }
    }
}

// 这里必须传double spin0, double spin1，虽然它们一直为0，不传就会乱掉，因为需要它们来初始化spin
HOOK_DEF(void, calculateShot_power_angle_spin,  u_long table_v,char **a2,u_long selectedBall,double power, double angle, double spin0, double spin1) {
    u_long mSelectedBall = cheto->mCGF->selectedBall();
    int teamType = cheto->mCGF->getTeamType(mSelectedBall);
    if (0 == teamType) {
        //只有我方击球才分析
        double my_power = cheto->mCGF->getControlsPower();
        double my_angle = cheto->mCGF->getControlsAngle();
        if (!cheto->mCGF->isEqual(power, my_power)) {
            RLOGE("calculateShot_power_angle_spin:power:%.15f,my_power:%.15f,%.15f,%d",
                  power, my_power, power - my_power, cheto->mCGF->isEqual(power, my_power));
        }

        if (!cheto->mCGF->isEqual(angle, my_angle)) {
            RLOGE("calculateShot_power_angle_spin:angle:%.15f,my_angle:%.15f,%.15f,%d",
                  angle, my_angle, angle - my_angle, cheto->mCGF->isEqual(angle, my_angle));
        }
    }
    orig_calculateShot_power_angle_spin(table_v, a2, selectedBall, power, angle, spin0, spin1);
}

HOOK_DEF(double, calculateFinalPower_forBall, u_long table_v, char **a2, double power, u_long ball) {
    double ret = orig_calculateFinalPower_forBall(table_v, a2, power, ball);
    safe_read(int, ballNumber, ball, cheto->mCGF->mCGD->Ball_number_off);
    double my_ret = cheto->mCGF->calculateFinalPower_forBall(ballNumber, power);
    if (!cheto->mCGF->isEqual(ret, my_ret)) {// 理论上要相等，不打印
        callstackLogcat(ANDROID_LOG_WARN, TAG);
        RLOGE("calculateFinalPower_forBall:ret:%.15f,my_ret:%.15f,%.15f,%d",
              ret, my_ret, ret - my_ret, cheto->mCGF->isEqual(ret, my_ret));
    }
    return ret;
}

chetoDebugAngle::chetoDebugAngle(chetoDebug *debug) {
    mDebug = debug;
    mCALC = debug->mCALC;
    mCGF = mCALC->mCGF;
}

u_long fixControlsAngle_off = 0;
u_long truncateValue_off = 0;
u_long getAngle_off = 0;
u_long getPower_off = 0;
u_long hasEnoughPower_off = 0;
u_long getControlsAngle_off = 0;
u_long getControlsPower_off = 0;
u_long takeActualShot_angle_spin_playSound_off = 0;
u_long calculateShot_power_angle_spin_off = 0;
u_long calculateFinalPower_forBall_off = 0;
void chetoDebugAngle::hook() const {
    if (strstr(mCALC->mCGF->mCGD->soname.c_str(), "-949.so")) {
        //36.3.4
        fixControlsAngle_off = 0xf2e400;
        truncateValue_off = 0xD754C8;
        getAngle_off = 0xe9a59c;
        getPower_off = 0xe9a4d8;
        hasEnoughPower_off = 0xe9aa10;
        getControlsAngle_off = 0xa2730c;
        getControlsPower_off = 0xa273a4;
        takeActualShot_angle_spin_playSound_off = 0xf2f6dc;
        calculateShot_power_angle_spin_off = 0xf2f5a0;
        calculateFinalPower_forBall_off = 0xf2f4a8;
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

    if (getPower_off) {
        shadowhook_hook_func_addr((void *) (sobase + getPower_off),
                                  (void *) new_getPower,
                                  (void **) &orig_getPower);
    }

    if (hasEnoughPower_off) {
        shadowhook_hook_func_addr((void *) (sobase + hasEnoughPower_off),
                                  (void *) new_hasEnoughPower,
                                  (void **) &orig_hasEnoughPower);
    }

    if (getControlsAngle_off) {
        shadowhook_hook_func_addr((void *) (sobase + getControlsAngle_off),
                                  (void *) new_getControlsAngle,
                                  (void **) &orig_getControlsAngle);
    }

    if (getControlsPower_off) {
        shadowhook_hook_func_addr((void *) (sobase + getControlsPower_off),
                                  (void *) new_getControlsPower,
                                  (void **) &orig_getControlsPower);
    }

    if (takeActualShot_angle_spin_playSound_off) {
        shadowhook_hook_func_addr((void *) (sobase + takeActualShot_angle_spin_playSound_off),
                                  (void *) new_takeActualShot_angle_spin_playSound,
                                  (void **) &orig_takeActualShot_angle_spin_playSound);
    }

    if (calculateShot_power_angle_spin_off) {
        shadowhook_hook_func_addr((void *) (sobase + calculateShot_power_angle_spin_off),
                                  (void *) new_calculateShot_power_angle_spin,
                                  (void **) &orig_calculateShot_power_angle_spin);
    }

    if (calculateFinalPower_forBall_off) {
        shadowhook_hook_func_addr((void *) (sobase + calculateFinalPower_forBall_off),
                                  (void *) new_calculateFinalPower_forBall,
                                  (void **) &orig_calculateFinalPower_forBall);
    }
}
