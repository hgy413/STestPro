#include "chetoDebug.h"
#include "chetoCalc.h"
#include "mystack.h"


chetoDebug::chetoDebug(chetoCalc *calc) {
    mCALC = calc;
    mPVR = new chetoDebugProcessVisualsRequired(this);
    mAngle = new chetoDebugAngle(this);
    mAds = new chetoDebugAds(this);
    mTransform = new chetoDebugTransform(this);
    mFirstCollision = new chetoDebugFirstCollision(this);
    mHandleCollision = new chetoDebugHandleCollision(this);
    mRotateBalls = new chetoDebugRotateBalls(this);
}

chetoDebug::~chetoDebug() {
    delete mPVR;
    delete mAngle;
    delete mAds;
    delete mTransform;
    delete mFirstCollision;
    delete mHandleCollision;
    delete mRotateBalls;
    mPVR = nullptr;
    mAngle = nullptr;
    mAds = nullptr;
    mTransform = nullptr;
    mFirstCollision = nullptr;
    mHandleCollision = nullptr;
    mRotateBalls = nullptr;
}

void chetoDebug::printCmpTable(std::string strTAG, u_long tableA, u_long tableB) {
    if (!isValidPtr(tableA) || !isValidPtr(tableB)) {
        RLOGE("%s tableA or tableB is null", strTAG.c_str());
        return;
    }

    if (tableA == tableB) {
        RLOGE("%s tableA and tableB pointer is same: %08x", strTAG.c_str(), tableA);
        return;
    }

    chetoGameData *mCGD = mCALC->mCGF->mCGD;

    // 获取两个table的balls
    safe_read(u_long, ballsA_v, tableA, mCGD->Table_mBalls_off);
    safe_read(u_long, ballsB_v, tableB, mCGD->Table_mBalls_off);

    if (!isValidPtr(ballsA_v) || !isValidPtr(ballsB_v)) {
        RLOGE("%s tableA or tableB balls is null", strTAG.c_str());
        return;
    }

    // 如果balls指针相同，直接返回
    if (ballsA_v == ballsB_v) {
        RLOGE("%s tableA and tableB balls pointer is same: %08x", strTAG.c_str(), ballsA_v);
        return;
    }

    // 遍历tableA的balls
    u_long v20A[16] = {0};
    u_long countA = mCALC->mCGF->countByEnumeratingWithState(ballsA_v, v20A);

    // 遍历tableB的balls
    u_long v20B[16] = {0};
    u_long countB = mCALC->mCGF->countByEnumeratingWithState(ballsB_v, v20B);

    RLOGE("%s table balls count: A=%d, B=%d", strTAG.c_str(), countA, countB);

    // 取较小的count进行比较，避免越界
    u_long minCount = (countA < countB) ? countA : countB;

    if (countA > 0 && countB > 0) {
        do {
            for (int i = 0; i < minCount; ++i) {
                safe_read(u_long, ballA, v20A[1], sizeof(u_long) * i);
                safe_read(u_long, ballB, v20B[1], sizeof(u_long) * i);

                if (isValidPtr(ballA) && isValidPtr(ballB)) {
                    // 比较球的数据，如果不同就打印
                    printCmpBall(strTAG + "[table]", ballA, ballB);
                }
            }

            // 继续枚举
            countA = mCALC->mCGF->countByEnumeratingWithState(ballsA_v, v20A);
            countB = mCALC->mCGF->countByEnumeratingWithState(ballsB_v, v20B);
            minCount = (countA < countB) ? countA : countB;

        } while (countA > 0 && countB > 0);
    }

    // 如果count不同，记录差异
    if (countA != countB) {
        RLOGE("%s table balls count mismatch: A=%d, B=%d", strTAG.c_str(), countA, countB);
    }
}

void chetoDebug::printCmpOsTable(std::string strTAG, u_long table, chetoCalcBackUp *BK) {
    if (!isValidPtr(table) || BK == nullptr) {
        RLOGE("%s table or BK is null", strTAG.c_str());
        return;
    }

    chetoGameData *mCGD = mCALC->mCGF->mCGD;
    // 获取系统table的balls
    safe_read(u_long, balls_v, table, mCGD->Table_mBalls_off);
    if (!isValidPtr(balls_v)) {
        RLOGE("%s table balls is null", strTAG.c_str());
        return;
    }

    // 遍历系统table的balls，统计数量
    u_long v20[16] = {0};
    u_long sysCount = mCALC->mCGF->countByEnumeratingWithState(balls_v, v20);

    // 遍历系统balls进行比较
    u_long v20_cmp[16] = {0};
    sysCount = mCALC->mCGF->countByEnumeratingWithState(balls_v, v20_cmp);
    RLOGE("%s table balls count: sys=%d, backup=%d", strTAG.c_str(), sysCount, BK->mCopyCount);
    if (sysCount != BK->mCopyCount) {
        RLOGE("%s table balls count mismatch: sys=%d, backup=%d", strTAG.c_str(), sysCount, BK->mCopyCount);
        return;
    }

    if (sysCount > 0) {
        do {
            for (int i = 0; i < sysCount; ++i) {
                safe_read(u_long, sysBall, v20_cmp[1], sizeof(u_long) * i);

                if (isValidPtr(sysBall)) {
                    // 获取系统球的number
                    int sysBallNumber = *(int *) (sysBall + mCGD->Ball_number_off);

                    // 使用BK的objectAtNumber通过ball number获取对应的备份球
                    chetoBkBallPtr backupBall = BK->objectAtNumber(sysBallNumber);

                    if (backupBall != nullptr) {
                        // 使用printCmpOsBall比较系统球和备份球
                        printCmpOsBall(strTAG + "[number:" + std::to_string(sysBallNumber) + "]",
                                         sysBall, backupBall);
                    } else {
                        RLOGE("%s sys ball number[%d] not found in backup", strTAG.c_str(), sysBallNumber);
                    }
                }
            }
            sysCount = mCALC->mCGF->countByEnumeratingWithState(balls_v, v20_cmp);
        } while (sysCount > 0);
    }
}

void chetoDebug::printCmpOsBall(std::string strTAG, u_long ball, chetoBkBallPtr ptr) {
    std::string result = printCmpOsBall_s(strTAG, ball, ptr);
    if (!result.empty()) {
        RLOGE("%s", result.c_str());
    }
}

void chetoDebug::printCmpBall(std::string strTAG, u_long ballA, u_long ballB) {
    std::string result = printCmpBall_s(strTAG, ballA, ballB);
    if (!result.empty()) {
        RLOGE("%s", result.c_str());
    }
}

void chetoDebug::printOwnBall(std::string strTAG, chetoBkBallPtr ptr) {
    std::string result = printOwnBall_s(strTAG, ptr);
    if (!result.empty()) {
        RLOGE("%s", result.c_str());
    }
}

void chetoDebug::printSysBall(std::string strTAG, u_long ball) {
    std::string result = printSysBall_s(strTAG, ball);
    if (!result.empty()) {
        RLOGE("%s", result.c_str());
    }
}

std::string chetoDebug::printCmpOsBall_s(std::string strTAG, u_long ball, chetoBkBallPtr ptr) {
    if (!isValidPtr(ball) || ptr == nullptr) {
        return "";
    }

    chetoGameData *mCGD = mCALC->mCGF->mCGD;

    // 读取系统球数据
    int sysBall_number = *(int *)(ball + mCGD->Ball_number_off);
    double *sysBall_position = (double *)(ball + mCGD->Ball_position_off);
    double *sysBall_velocity = (double *)(ball + mCGD->Ball_velocity_off);
    double *sysBall_spin = (double *)(ball + mCGD->Ball_spin_off);

    // 读取自定义球数据
    int ownBall_number = ptr->getBallNumber();
    double *ownBall_position = ptr->getBallPosition();
    double *ownBall_velocity = ptr->getBallVelocity();
    double *ownBall_spin = ptr->getBallSpin();

    // 比较关键数据
    if (sysBall_number != ownBall_number
        || false == isEqual(sysBall_position[0], ownBall_position[0])
        || false == isEqual(sysBall_position[1], ownBall_position[1])
        || false == isEqual(sysBall_velocity[0], ownBall_velocity[0])
        || false == isEqual(sysBall_velocity[1], ownBall_velocity[1])
        || false == isEqual(sysBall_spin[0], ownBall_spin[0])
        || false == isEqual(sysBall_spin[1], ownBall_spin[1])
        || false == isEqual(sysBall_spin[2], ownBall_spin[2])
            ) {
        std::string result = strTAG + "[cmp not same]:\n";
        result += "\t" + printSysBall_s(strTAG + "[sysBall]", ball);
        result += "\t" + printOwnBall_s(strTAG + "[ownBall]", ptr);
        return result;
    } else {
        std::string result =printSysBall_s(strTAG + "[cmp same]", ball);;
        return result;
    }

    return "";
}

std::string chetoDebug::printCmpBall_s(std::string strTAG, u_long ballA, u_long ballB) {
    if (isValidPtr(ballA) && isValidPtr(ballB)) {
        chetoGameData *mCGD = mCALC->mCGF->mCGD;
        int ballA_number = *(int *) (ballA + mCGD->Ball_number_off);
        double *ballA_position = (double *) (ballA + mCGD->Ball_position_off);
        double *ballA_velocity = (double *) (ballA + mCGD->Ball_velocity_off);
        double *ballA_spin = (double *) (ballA + mCGD->Ball_spin_off);

        int ballB_number = *(int *) (ballB + mCGD->Ball_number_off);
        double *ballB_position = (double *) (ballB + mCGD->Ball_position_off);
        double *ballB_velocity = (double *) (ballB + mCGD->Ball_velocity_off);
        double *ballB_spin = (double *) (ballB + mCGD->Ball_spin_off);

        if (ballA_number != ballB_number
            || false ==isEqual(ballA_position[0], ballB_position[0])
            || false ==isEqual(ballA_position[1], ballB_position[1])
            || false ==isEqual(ballA_velocity[0], ballB_velocity[0])
            || false ==isEqual(ballA_velocity[1], ballB_velocity[1])
            || false ==isEqual(ballA_spin[0], ballB_spin[0])
            || false ==isEqual(ballA_spin[1], ballB_spin[1])
            || false ==isEqual(ballA_spin[2], ballB_spin[2])
                ) {
            std::string result = strTAG + "[cmp not same]:\n";
            result += "\t" + printSysBall_s(strTAG + "[ballA]", ballA) ;
            result += "\t" + printSysBall_s(strTAG + "[ballB]", ballB);
            return result;
        } else {
            std::string result =printSysBall_s(strTAG + "[cmp same]", ballA);;
            return result;
        }
    }

    return "";
}

std::string chetoDebug::printOwnBall_s(std::string strTAG, chetoBkBallPtr ptr) {
    if (ptr == nullptr) {
        return "";
    }

    int number = ptr->getBallNumber();
    double *position = ptr->getBallPosition();
    double *velocity = ptr->getBallVelocity();
    double *spin = ptr->getBallSpin();
    int state = ptr->getBallState();
    double mass = ptr->getBallMass();
    bool modified = ptr->mModified;
    bool movable = ptr->mMovable;
    double friction = ptr->mBallSettings.friction();
    double restitution = ptr->mBallSettings.restitution();
    return printBallInfo_s(strTAG, number, position, velocity, spin, mass, state, modified, movable, friction, restitution);
}

std::string chetoDebug::printSysBall_s(std::string strTAG, u_long ball) {
    if (!isValidPtr(ball)) {
        return "";
    }

    chetoGameData *mCGD = mCALC->mCGF->mCGD;
    int number = *(int *)(ball + mCGD->Ball_number_off);
    double *position = (double *)(ball + mCGD->Ball_position_off);
    double *velocity = (double *)(ball + mCGD->Ball_velocity_off);
    double *spin = (double *)(ball + mCGD->Ball_spin_off);
    int state = *(int *)(ball + mCGD->Ball_state_off);
    double mass = *(double *)(ball + mCGD->Ball_mass_off);
    bool modified = *(bool *)(ball + mCGD->Ball_modified_off);
    bool movable = *(bool *)(ball + mCGD->Ball_movable_off);
    safe_read(u_long, ballSettings, ball, mCGD->Ball_settings_off);
    safe_read(double, friction, ballSettings, mCGD->BaseSoccerBallSettings_mFriction_off);
    safe_read(double, restitution, ballSettings, mCGD->BaseSoccerBallSettings_mRestitution_off);

    return printBallInfo_s(strTAG, number, position, velocity, spin, mass, state, modified, movable, friction, restitution);
}

std::string chetoDebug::printBallInfo_s(std::string strTAG, int number, double *position,
                                        double *velocity, double *spin,  double mass,  int state, bool modified, bool movable,
                                        double friction, double restitution) {
    // 安全检查
    if (!position || !velocity || !spin) {
        return "";
    }

    char buff[600];
    bool isSpinZero = (spin[0] == 0.0 && spin[1] == 0.0 && spin[2] == 0.0);
    bool isVelocityZero = (velocity[0] == 0.0 && velocity[1] == 0.0);

    // 构建格式字符串
    std::string format = strTAG + " n[%d]:p:{%0.15f-%0.15f}";

    if (!isVelocityZero && !isSpinZero) {
        // velocity和spin都不为0
        snprintf(buff, sizeof(buff),
                 "%s n[%d]:p:{%0.15f-%0.15f},v:{%0.15f-%0.15f},s:{%0.15f-%0.15f-%0.15f}, mass:%.15f, st:%d, md:%d, mv:%d, f:%.15f, r:%.15f\n",
                 strTAG.c_str(), number, position[0], position[1], velocity[0], velocity[1],
                 spin[0], spin[1], spin[2], mass, state, modified, movable, friction, restitution);
    } else if (isVelocityZero && !isSpinZero) {
        // 只有velocity为0
        snprintf(buff, sizeof(buff),
                 "%s n[%d]:p:{%0.15f-%0.15f},s:{%0.15f-%0.15f-%0.15f}, mass:%.15f, st:%d, md:%d, mv:%d, f:%.15f, r:%.15f\n",
                 strTAG.c_str(), number, position[0], position[1],
                 spin[0], spin[1], spin[2], mass, state, modified, movable, friction, restitution);
    } else if (!isVelocityZero && isSpinZero) {
        // 只有spin为0
        snprintf(buff, sizeof(buff),
                 "%s n[%d]:p:{%0.15f-%0.15f},v:{%0.15f-%0.15f}, mass:%.15f, st:%d, md:%d, mv:%d, f:%.15f, r:%.15f\n",
                 strTAG.c_str(), number, position[0], position[1],
                 velocity[0], velocity[1], mass, state, modified, movable, friction, restitution);
    } else {
        // velocity和spin都为0
        snprintf(buff, sizeof(buff),
                 "%s n[%d]:p:{%0.15f-%0.15f}, mass:%.15f, st:%d, md:%d, mv:%d, f:%.15f, r:%.15f\n",
                 strTAG.c_str(), number, position[0], position[1], mass, state, modified, movable, friction, restitution);
    }

    return std::string(buff);
}


std::set<u_long> logOnceSet;
HOOK_DEF(u_long, getClassFunc, u_long param, char** funOffset) {
    u_long funAddr = orig_getClassFunc(param, funOffset);
    std::string strFunName = *funOffset;
    u_long realAddr = funAddr - cheto->mCGF->mCGD->sobase;
//    if (logOnceSet.find(realAddr) == logOnceSet.end()) {
//        logOnceSet.insert(realAddr);
//        RLOGE("getClassFunc:param:%08x, funOffset:%s, (IDA)funAddr:%p", param, strFunName.c_str(), realAddr);
//    }
    // 只在process_visualsRequired执行期间打印getClassFunc信息
    if (logOnceSet.find(realAddr) == logOnceSet.end()
        && cheto->mDebug->mPVR->mIsInProcessVisualsRequired
        ) {
        u_long mainManager_v = cheto->mCGF->mainManager();
        u_long gameManager_v = cheto->mCGF->gameManager();
        u_long menuManager_v = cheto->mCGF->menuManager();
        u_long adsManager_v = cheto->mCGF->adsManager();
        u_long stateManager_v = cheto->mCGF->stateManager();
        u_long table_v = cheto->mCGF->table();
        u_long soccerControls_v = cheto->mCGF->soccerControls();
        bool isInsert = true;
        if (mainManager_v !=0 && param == mainManager_v) {
            RLOGE("getClassFunc:param:%08x[mainManager_v], funOffset:%s, (IDA)funAddr:%p", param, strFunName.c_str(), realAddr);
        } else if (gameManager_v != 0 && param == gameManager_v) {
            RLOGE("getClassFunc:param:%08x[gameManager_v], funOffset:%s, (IDA)funAddr:%p", param, strFunName.c_str(), realAddr);
        } else if (menuManager_v != 0 && param == menuManager_v) {
            RLOGE("getClassFunc:param:%08x[menuManager_v], funOffset:%s, (IDA)funAddr:%p", param, strFunName.c_str(), realAddr);
        } else if (adsManager_v != 0 && param == adsManager_v) {
            RLOGE("getClassFunc:param:%08x[adsManager_v], funOffset:%s, (IDA)funAddr:%p", param, strFunName.c_str(), realAddr);
        } else if (stateManager_v != 0 && param == stateManager_v) {
            RLOGE("getClassFunc:param:%08x[stateManager_v], funOffset:%s, (IDA)funAddr:%p", param, strFunName.c_str(), realAddr);
        } else if (table_v != 0 && param == table_v) {
            RLOGE("getClassFunc:param:%08x[table_v], funOffset:%s, (IDA)funAddr:%p", param, strFunName.c_str(), realAddr);
        } else if (soccerControls_v != 0 && param == soccerControls_v) {
            RLOGE("getClassFunc:param:%08x[soccerControls_v], funOffset:%s, (IDA)funAddr:%p", param, strFunName.c_str(), realAddr);
        } else {
            RLOGE("getClassFunc:param:%08x, funOffset:%s, (IDA)funAddr:%p", param, strFunName.c_str(), realAddr);
        }
        if (isInsert) {
            logOnceSet.insert(realAddr);
        }
    }
    return funAddr;
}

bool chetoDebug::isSimilar(double a1, double a2) {
    return  mCALC->mCGF->isSimilar(a1, a2);;
}

bool chetoDebug::isEqual(double a1, double a2) {
    return mCALC->mCGF->isEqual(a1, a2);
}

u_long getClassFunc_off = 0;
void chetoDebug::hookSys() {
    if (!mIsEnableDebug || mIsInitHook) {
        return;
    }
    mIsInitHook = true;
    if (shadowhook_get_init_errno() != SHADOWHOOK_ERRNO_OK) {
        shadowhook_init(SHADOWHOOK_MODE_UNIQUE, false);
    }

    if (mCALC->mCGF->mCGD->soname.c_str(), "-961.so") {
        //36.4.1
        //getClassFunc_off = 0x11AE738;// SubstrateHook只能hook内部函数0x11A6864
    }

    u_long sobase = mCALC->mCGF->mCGD->sobase;
    if (getClassFunc_off) {
        shadowhook_hook_func_addr((void *) (sobase + getClassFunc_off),
                       (void *) new_getClassFunc,
                       (void **) &orig_getClassFunc);
    }

    mPVR->hook();
    mAngle->hook();
    mAds->hook();
//    mTransform->hook();
    mFirstCollision->hook();
    mHandleCollision->hook();
    mRotateBalls->hook();
}