#include "chetoDebugHandleCollision.h"
#include "chetoCalc.h"
#include "chetoDebug.h"
#include "chetoGameFunc.h"
#include "mystack.h"

HOOK_DEF(void, handleCollision, u_long table_v, char** a2, u_long collision) {
    // RLOGE("handleCollision:table_v:%lx[%lx],collision:%lx, time:%.15f", table_v, cheto->mCGF->table(), collision, cheto->mCGF->cc_time(collision));
    cheto->mDebug->mHandleCollision->mIsInHandleCollision = true;
    // orig_handleCollision(table_v, a2, collision);
    cheto->mCGF->cc_handleCollision_easy(table_v, collision);
    cheto->mDebug->mHandleCollision->mIsInHandleCollision = false;
}

HOOK_DEF(void, setTime, u_long collision, char **a2, double time) {
    double currentTime = cheto->mCGF->cc_time(collision);
    double  my_time = currentTime + (double)(cheto->mCGF->cc_get_monotonic_time_ns() / 1000000);
    if (!cheto->mCGF->isEqual(my_time, time)) {
        RLOGE("setTime:collision:%lx, time:%.15f, my_time:%.15f", collision, time, my_time);
    }
   cheto->mCGF->cc_setTime(collision, time);
}

HOOK_DEF(void , adjustSpinZWithAngle, u_long ball_v, double angle) {
    // 这里不需要打印
    //RLOGE("adjustSpinZWithAngle:ball_v:%lx, angle:%.15f", ball_v, angle);
    cheto->mCGF->cc_adjustSpinZWithAngle(ball_v, angle);
}

HOOK_DEF(void, updateVelocity_ballA_ballB, u_long ballA, u_long ballB_) {
    // 这里不需要打印
    //RLOGE("updateVelocity_ballA_ballB:ballA:%lx, ballB:%lx", ballA, ballB_);
    cheto->mCGF->cc_updateVelocity_ballA_ballB(ballA, ballB_);
}

HOOK_DEF(void, updateVelocitySpin_BallLine, u_long ballA, double angle, double edgeRestitutionFactor) {
    // 这里不需要打印
    //RLOGE("updateVelocitySpin_BallLine:ballA:%lx, angle:%.15f, edgeRestitutionFactor:%.15f", ballA, angle, edgeRestitutionFactor);
    cheto->mCGF->cc_updateVelocitySpin_BallLine(ballA, angle, edgeRestitutionFactor);
}

HOOK_DEF(int, checkGoal, u_long table_v, char** a2, u_long ball_v) {
    // 这里不需要打印
    int ret = orig_checkGoal(table_v, a2, ball_v);
    int my_ret = cheto->mCGF->cc_checkGoal(table_v, ball_v);
    if ( ret != my_ret) {
        RLOGE("checkGoal:table_v:%lx, ball_v:%lx, mFlipped:%d, ret:%d, my_ret:%d",
              table_v,
              ball_v,
              *(bool *)(table_v + cheto->mCGF->mCGD->Table_mFlipped_off),
              ret,
              my_ret);
    }

    return ret;
}


HOOK_DEF(double , edgeRestitutionFactor, u_long soccerTableSettings_v, char* a2) {
    // 这里不需要打印
    double factor = orig_edgeRestitutionFactor(soccerTableSettings_v, a2);
    double my_factor = cheto->mCGF->edgeRestitutionFactor();
    if (!cheto->mCGF->isEqual(my_factor, factor)) {
        // 打印是1.0
        RLOGE("edgeRestitutionFactor:soccerTableSettings_v:%lx, factor:%.15f, my_factor:%.15f", soccerTableSettings_v, factor, my_factor);
    }
    return factor;
}

HOOK_DEF(double, scoreHeight, u_long soccerTableSettings_v, char* a2) {
    // 这里不需要打印
    double factor = orig_scoreHeight(soccerTableSettings_v, a2);
    double my_factor = cheto->mCGF->scoreHeight();
    if (!cheto->mCGF->isEqual(my_factor, factor)) {
        // 打印是54.092594146728516
        //RLOGE("scoreHeight:soccerTableSettings_v:%lx, factor:%.15f, my_factor:%.15f", soccerTableSettings_v, factor, my_factor);
    }
    return factor;
}

HOOK_DEF(double, scoreLine, u_long soccerTableSettings_v, char* a2) {
    // 这里不需要打印
    double factor = orig_scoreLine(soccerTableSettings_v, a2);
    double my_factor = cheto->mCGF->scoreLine();
    if (!cheto->mCGF->isEqual(my_factor, factor)) {
        // 打印是129.939804077148438
        //RLOGE("scoreLine:soccerTableSettings_v:%lx, factor:%.15f, my_factor:%.15f", soccerTableSettings_v, factor, my_factor);
    }
    return factor;
}


HOOK_DEF(double, restitution, u_long baseSoccerBallSettings_v, char* a2) {
    // 这里不需要打印
    double factor = orig_restitution(baseSoccerBallSettings_v, a2);
    double my_factor = cheto->mCGF->restitution(baseSoccerBallSettings_v);
    if (!cheto->mCGF->isEqual(my_factor, factor)) {
        // 0.730000019073486 或  0.620000004768372
        RLOGE("restitution:baseSoccerBallSettings_v:%lx, factor:%.15f, my_factor:%.15f", baseSoccerBallSettings_v, factor, my_factor);
    }
    return factor;
}

HOOK_DEF(bool, isOnGoldenShotGame, u_long gameManager_v, char** a2) {
    // 这里不需要打印
    bool ret = orig_isOnGoldenShotGame(gameManager_v, a2);
    bool my_ret = cheto->mCGF->isOnGoldenShotGame();
    if (ret != my_ret) {
        RLOGE("isOnGoldenShotGame:gameManager_v:%lx, ret:%d, my_ret:%d", gameManager_v, ret, my_ret);
    }
    return ret;
}

HOOK_DEF(bool, isKindOfClass, u_long obj, char** a2, u_long clssObj) {
    bool ret = orig_isKindOfClass(obj, nullptr, clssObj);
    bool my_ret = cheto->mCGF->cc_isKindOfClass(obj, clssObj);
    if (ret != my_ret) {
        RLOGE("isKindOfClass:obj:%lx, clssObj:%lx, ret:%d, my_ret:%d", obj, clssObj, ret, my_ret);
    }
    return ret;
}

chetoDebugHandleCollision::chetoDebugHandleCollision(chetoDebug *debug) {
    mDebug = debug;
    mCALC = debug->mCALC;
    mCGF = mCALC->mCGF;
}

u_long handleCollision_off = 0;
u_long  setTime_off = 0;
u_long adjustSpinZWithAngle_off = 0;
u_long updateVelocity_ballA_ballB_off = 0;
u_long updateVelocitySpin_BallLine_off = 0;
u_long checkGoal_off = 0;
u_long edgeRestitutionFactor_off = 0;
u_long scoreHeight_off = 0;
u_long  scoreLine_off = 0;
u_long restitution_off = 0;
u_long isOnGoldenShotGame_off = 0;
u_long isKindOfClass_off  = 0;
void chetoDebugHandleCollision::hook() const {
    // 在这里实现hook逻辑
    if (strstr(mCALC->mCGF->mCGD->soname.c_str(), "-961.so")) {
        //36.4.1
        handleCollision_off = 0xF3C530;
        setTime_off = 0x956954;
        adjustSpinZWithAngle_off = 0xD7DA78;
        updateVelocity_ballA_ballB_off = 0xD7D710;
        updateVelocitySpin_BallLine_off = 0xD7DB50;
        checkGoal_off = 0xF38958;
        edgeRestitutionFactor_off = 0xed599c;
        scoreHeight_off = 0xed59b4;
        scoreLine_off = 0xed59a8;
        restitution_off = 0xed0e98;
        isOnGoldenShotGame_off = 0xa29c64;
        isKindOfClass_off = 0x11fa1ec;
    }

    // hook
    u_long sobase = mCALC->mCGF->mCGD->sobase;
    if (handleCollision_off) {
        shadowhook_hook_func_addr((void *) (sobase + handleCollision_off),
                                  (void *) new_handleCollision,
                                  (void **) &orig_handleCollision);
    }

    if (setTime_off) {
        shadowhook_hook_func_addr((void *) (sobase + setTime_off),
                                  (void *) new_setTime,
                                  (void **) &orig_setTime);
    }

    if (adjustSpinZWithAngle_off) {
        shadowhook_hook_func_addr((void *) (sobase + adjustSpinZWithAngle_off),
                                  (void *) new_adjustSpinZWithAngle,
                                  (void **) &orig_adjustSpinZWithAngle);
    }

    if (updateVelocity_ballA_ballB_off) {
        shadowhook_hook_func_addr((void *) (sobase + updateVelocity_ballA_ballB_off),
                                  (void *) new_updateVelocity_ballA_ballB,
                                  (void **) &orig_updateVelocity_ballA_ballB);
    }

    if (updateVelocitySpin_BallLine_off) {
        shadowhook_hook_func_addr((void *) (sobase + updateVelocitySpin_BallLine_off),
                                  (void *) new_updateVelocitySpin_BallLine,
                                  (void **) &orig_updateVelocitySpin_BallLine);
    }

    if (checkGoal_off) {
        shadowhook_hook_func_addr((void *) (sobase + checkGoal_off),
                                  (void *) new_checkGoal,
                                  (void **) &orig_checkGoal);
    }

    if (edgeRestitutionFactor_off) {
        shadowhook_hook_func_addr((void *) (sobase + edgeRestitutionFactor_off),
                                  (void *) new_edgeRestitutionFactor,
                                  (void **) &orig_edgeRestitutionFactor);
    }

    if (scoreHeight_off) {
        shadowhook_hook_func_addr((void *) (sobase + scoreHeight_off),
                                  (void *) new_scoreHeight,
                                  (void **) &orig_scoreHeight);
    }

    if (scoreLine_off) {
        shadowhook_hook_func_addr((void *) (sobase + scoreLine_off),
                                  (void *) new_scoreLine,
                                  (void **) &orig_scoreLine);
    }

    if (restitution_off) {
        shadowhook_hook_func_addr((void *) (sobase + restitution_off),
                                  (void *) new_restitution,
                                  (void **) &orig_restitution);
    }

    if (isOnGoldenShotGame_off) {
        shadowhook_hook_func_addr((void *) (sobase + isOnGoldenShotGame_off),
                                  (void *) new_isOnGoldenShotGame,
                                  (void **) &orig_isOnGoldenShotGame);
    }

    if (isKindOfClass_off) {
        shadowhook_hook_func_addr((void *) (sobase + isKindOfClass_off),
                                  (void *) new_isKindOfClass,
                                  (void **) &orig_isKindOfClass);
    }
}

