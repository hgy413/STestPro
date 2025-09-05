#include "chetoGameFunc.h"
#include "chetoCalc.h"
#include "core/log.h"

chetoGameFunc::chetoGameFunc(chetoCalc* calc) : chetoGameFixFunc(calc) {
    mCGD = new chetoGameData();
    mGP = calc->mGP; // mGP在它之前初始化
}

chetoGameFunc::~chetoGameFunc() {
    delete mCGD;
}

u_long chetoGameFunc::mainManager() {
    return mGP->mMainManager;
}

u_long chetoGameFunc::gameManager() {
    return mGP->mGameManager;
}

u_long chetoGameFunc::menuManager() {
    return mGP->mMenuManager;
}

u_long chetoGameFunc::adsManager() {
    return mGP->mAdsManager;
}

u_long chetoGameFunc::userInfo() {
    return mGP->userInfo();
}

u_long chetoGameFunc::stateManager() {
    return mGP->mStateManager;
}

int chetoGameFunc::getMenuStateId() {
    u_long menuManager_v = menuManager();
    if (isValidPtr(menuManager_v) && mCGD->getMenuState_fun_off != 0) { // 兼容旧版本
        int (*getMenuStateId_func)(u_long a1);
        *(u_long *) (&getMenuStateId_func) = (u_long) (mCGD->sobase + mCGD->getMenuState_fun_off);
        return getMenuStateId_func(menuManager_v);
    }

    return 0; // 从 onBackButtonPressed_sub的switch来看，没有为0的处理
}

void chetoGameFunc::setIsPayingCustomer(bool isPayingCustomer) {
    u_long userInfo_v = userInfo();
    safe_read(bool, cur_isPayingCustomer_v, userInfo_v, mCGD->UserInfo_mIsPayingCustomer_off);
    if (isValidPtr(userInfo_v) && cur_isPayingCustomer_v != isPayingCustomer) {
        RLOGE("setIsPayingCustomer: %s", isPayingCustomer ? "true" : "false");
        *(bool *) (userInfo_v + mCGD->UserInfo_mIsPayingCustomer_off) = isPayingCustomer;
    }
}

u_long chetoGameFunc::table() {
    return mGP->mTable; // 直接从mGP中获取
}

u_long chetoGameFunc::soccerControls() {
    return mGP->mSoccerControls; // 直接从mGP中获取
}

u_long chetoGameFunc::playgroundNode() {
    u_long table_v = table();
    if (isValidPtr(table_v)) {
        safe_read(u_long, playgroundNode_v, table_v, mCGD->Table_mPlaygroundNode_off)
        return playgroundNode_v;
    }
    return 0;
}

bool chetoGameFunc::wasSomethingMoving() {
    u_long table_v = table();
    if (isValidPtr(table_v)) {
        safe_read(bool, wasSomethingMoving_v, table_v, mCGD->Table_mWasSomethingMoving_off)
        return wasSomethingMoving_v;
    }
    return false;
}

u_long chetoGameFunc::selectedBall() {
    u_long table_v = table();
    if (!isValidPtr(table_v)) {
        return 0;
    }
    safe_read(u_long, mSelectedBall, table_v, cheto->mCGF->mCGD->Table_mSelectedBall_off);
    return mSelectedBall;
}

u_long chetoGameFunc::tableShape() {// 返回是vector, 注意这里是直接 +
    u_long table_v = table();
    if (isValidPtr(table_v)) {
        return (table_v + mCGD->Table_mTableShape_off);
    }
    return 0;
}

int chetoGameFunc::getTeamType(u_long ball) {
    if (!isValidPtr(ball)) {
        return -1; // 无效指针
    }
    u_long ballTeamId = *(u_long *) (ball + mCGD->Ball_team_off); // 球的队伍类型
    // 如果是小足球
    if (ballTeamId == 0) {
        return 2; // 小足球
    } else {
        // 确定我方队伍ID
        u_long myTeamId;
        if (mGP->mFlipped == false) {
            myTeamId = mGP->mTeam1; // 我方是team1
        } else {
            myTeamId = mGP->mTeam2; // 我方是team2
        }
        // 判断球是我方还是对手方
        if (ballTeamId == myTeamId) {
            return 0; // 我方球
        } else {
            return 1; // 对手球
        }
    }
}

u_long chetoGameFunc::soccerTableSettings() {
    u_long table_v = table();
    if (isValidPtr(table_v)) {
        safe_read(u_long, soccerTableSettings_v, table_v, mCGD->Table_mTableSettings_off)
        return soccerTableSettings_v;
    }
    return 0;
}

double  chetoGameFunc::frictionFactor() {
    u_long soccerTableSettings_v = soccerTableSettings();
    if (isValidPtr(soccerTableSettings_v)) {
        safe_read(double, frictionFactor_v, soccerTableSettings_v, mCGD->SoccerTableSettings_mFrictionFactor_off)
        return frictionFactor_v;
    }
    return 0.0; // 默认返回0.0
}

double  chetoGameFunc::edgeRestitutionFactor() {
    u_long soccerTableSettings_v = soccerTableSettings();
    if (isValidPtr(soccerTableSettings_v)) {
        safe_read(double, edgeRestitutionFactor_v, soccerTableSettings_v, mCGD->SoccerTableSettings_mEdgeRestitutionFactor_off)
        return edgeRestitutionFactor_v;
    }
    return 0.0; // 默认返回0.0
}

double  chetoGameFunc::scoreHeight() {
    u_long soccerTableSettings_v = soccerTableSettings();
    if (isValidPtr(soccerTableSettings_v)) {
        safe_read(double, scoreHeight_v, soccerTableSettings_v, mCGD->SoccerTableSettings_mScoreHeight_off)
        return scoreHeight_v;
    }
    return 0.0; // 默认返回0.0
}

double  chetoGameFunc::scoreLine() {
    u_long soccerTableSettings_v = soccerTableSettings();
    if (isValidPtr(soccerTableSettings_v)) {
        safe_read(double, scoreLine_v, soccerTableSettings_v, mCGD->SoccerTableSettings_mScoreLine_off)
        return scoreLine_v;
    }
    return 0.0; // 默认返回0.0
}

u_long chetoGameFunc::baseSoccerBallSettings(u_long ball) {
    if (!isValidPtr(ball)) {
        return 0; // 无效指针
    }
    safe_read(u_long, baseSoccerBallSettings_v, ball, mCGD->Ball_settings_off)
    return baseSoccerBallSettings_v;
}

double chetoGameFunc::friction(u_long baseSoccerBallSettings_v) {
    if (isValidPtr(baseSoccerBallSettings_v)) {
        safe_read(double, friction_v, baseSoccerBallSettings_v,
                  mCGD->BaseSoccerBallSettings_mFriction_off)
        return friction_v;
    }
    return 0.0; // 默认返回0.0
}

double chetoGameFunc::restitution(u_long baseSoccerBallSettings_v) {
    if (isValidPtr(baseSoccerBallSettings_v)) {
        safe_read(double, restitution_v, baseSoccerBallSettings_v,
                  mCGD->BaseSoccerBallSettings_mRestitution_off)
        return restitution_v;
    }
    return 0.0; // 默认返回0.0
}

bool chetoGameFunc::onTable(u_long ball) {
    return *(int*)(ball + mCGD->Ball_state_off)  == 1;
}

u_long chetoGameFunc::getBallByNumber(u_long table_v, int index) {
    if (!isValidPtr(table_v)) {
        return 0;
    }
    safe_read(u_long, balls_v, table_v, mCGD->Table_mBalls_off)
    if (!isValidPtr(balls_v)) {
        return 0;
    }

    u_long v20[22] = {0};
    u_long count = countByEnumeratingWithState(balls_v, v20);
    if (count) {
        do {
            for (int i = 0; i < count; ++i) {
                safe_read(u_long, ball, v20[1], sizeof(u_long) * i);
                if (isValidPtr(ball)) {
                    safe_read(int, ballNum, ball, mCGD->Ball_number_off); // 注意，number是int
                    if (ballNum == index) {
                        return ball;
                    }
                }
            }
            count = countByEnumeratingWithState(balls_v, v20);
        } while (count);
    }
    return 0;
}

// angle + power
void chetoGameFunc::calcFirstVelocity_my(double* startVelocity, double* startSpin,
                                         int selectBallNum, double angle, double power) {
    double spin0 = 0.0;
    double spin1 = 0.0;
    double adjustPower = 1.0;
    if (power <= 1.0) {
        adjustPower = power;
        if (power < 0.0) {
            adjustPower = 0.0;
        }
    }
    u_long table_v = table();
    double finalPower = 0.0;
    if (isValidPtr(table_v)) {
        finalPower = calculateFinalPower_forBall(selectBallNum, adjustPower);
    }
    chetoCalcBackUp* mBK = mCalc->mBK;
    chetoBkBallPtr ballPtr = mBK->objectAtNumber(selectBallNum);
    if (ballPtr != nullptr) {
        double spin_force = spin1 * -0.689655172 * finalPower; // 原 v12
        double sin_angle = sin(angle);                         // 原 v13
        double cos_angle = cos(angle);                         // 原 v14
        double radius = ballPtr->mRadius;
        startSpin[2] = spin0 * 0.689655172 * finalPower / radius; // spin2
        startVelocity[0] = finalPower * cos_angle;                // velocity0
        startVelocity[1] = finalPower * sin_angle;                // velocity1
        startSpin[0] = -(sin_angle * (spin_force / radius));      // spin0
        startSpin[1] = cos_angle * (spin_force / radius);         // spin1
    } else {
        // 如果没有找到对应的球，返回0速度和0旋转
        startVelocity[0] = 0.0;
        startVelocity[1] = 0.0;
        startSpin[0] = 0.0;
        startSpin[1] = 0.0;
        startSpin[2] = 0.0;
    }
}

double chetoGameFunc::getControlsPower() {
    u_long soccerControls_v = soccerControls();
    if (!isValidPtr(soccerControls_v)) {
        return 0.0;
    }
    double power = getPower();
    double truncatedPower = truncateValue(power);
    return truncatedPower;
}

double chetoGameFunc::getControlsAngle() {
    u_long soccerControls_v = soccerControls();
    if (!isValidPtr(soccerControls_v)) {
        return 0.0;
    }

    double angle = getAngle();
    double fixAngle = fixControlsAngle(angle);
    double truncatedAngle = truncateValue(fixAngle);
    return truncatedAngle;
}

double chetoGameFunc::fixControlsAngle(double angle) {
    u_long table_v = table();
    if (!isValidPtr(table_v) || !mGP->mFlipped) {
        return angle;
    }
    // 虽然在IDA中显示 3.14159265 ，但实际上是M_PI，因为通过 hook fixControlsAngle,
    // 然后比较 isEqual，发现肯定是 M_PI
    return M_PI - angle;
}

#define THRESHOLD_VALUE 10000.0
double chetoGameFunc::truncateValue(double value) {
    if (fabs(value) >= THRESHOLD_VALUE) {
        return floor(value);// 向下取整
    } else {
        char s[256];
        snprintf(s, sizeof(s), "%lf", value);  // 格式化为字符串
        size_t truncatePos = (value >= 0.0) ? 6 : 7;  // 正数保留 6 位，负数保留 7 位
        size_t len = strlen(s);
        if (len > truncatePos) {
            s[truncatePos] = '\0';  // 截断字符串
        }
        double result;
        sscanf(s, "%lf", &result);  // 转换回 double
        return result;
    }
}

double chetoGameFunc::getAngle() {
    u_long soccerControls_v = soccerControls();
    if (!isValidPtr(soccerControls_v)) {
        return 0.0;
    }

    // 读取虚拟力量中心坐标 (x, y)
    safe_read(double, centerX, soccerControls_v, mCGD->SoccerControls_virtualPowerCenter_off);
    safe_read(double, centerY, soccerControls_v, mCGD->SoccerControls_virtualPowerCenter_off + 8);

    // 读取虚拟力量点坐标 (x, y)
    safe_read(double, pointX, soccerControls_v, mCGD->SoccerControls_virtualPowerPoint_off);
    safe_read(double, pointY, soccerControls_v, mCGD->SoccerControls_virtualPowerPoint_off + 8);

    // 使用atan2计算角度
    return atan2(pointY - centerY, pointX - centerX);
}

double chetoGameFunc::getPower() {
    u_long soccerControls_v = soccerControls();
    if (!isValidPtr(soccerControls_v)) {
        return 0.0;
    }

    if (!hasEnoughPower()) {
        return 0.0; // 如果没有足够的力量，返回0
    }

    // 使用safe_read读取virtualPowerCenter和virtualPowerPoint坐标
    safe_read(double, centerX, soccerControls_v, mCGD->SoccerControls_virtualPowerCenter_off);
    safe_read(double, centerY, soccerControls_v, mCGD->SoccerControls_virtualPowerCenter_off + 8);
    safe_read(double, pointX, soccerControls_v, mCGD->SoccerControls_virtualPowerPoint_off);
    safe_read(double, pointY, soccerControls_v, mCGD->SoccerControls_virtualPowerPoint_off + 8);

    // 计算距离
    double deltaX = centerX - pointX;
    double deltaY = centerY - pointY;
    double distance = sqrt(deltaX * deltaX + deltaY * deltaY);

    // maxPower的两个值
    double maxPower[2] = {69.732283464566791, 133.942779776961970};
    double maxPowerValue = maxPower[mGP->mIsTableMode ? 1 : 0];

    // 计算力量比例
    double powerRatio = distance / maxPowerValue;

    // 返回最小值，不超过1.0
    return fmin(powerRatio, 1.0);
}

bool chetoGameFunc::hasEnoughPower() {
    u_long soccerControls_v = soccerControls();
    if (!isValidPtr(soccerControls_v)) {
        return false;
    }

    // 使用safe_read读取virtualPowerCenter和virtualPowerPoint坐标
    safe_read(double, centerX, soccerControls_v, mCGD->SoccerControls_virtualPowerCenter_off);
    safe_read(double, centerY, soccerControls_v, mCGD->SoccerControls_virtualPowerCenter_off + 8);
    safe_read(double, pointX, soccerControls_v, mCGD->SoccerControls_virtualPowerPoint_off);
    safe_read(double, pointY, soccerControls_v, mCGD->SoccerControls_virtualPowerPoint_off + 8);

    // 计算当前力量值
    double curPower = sqrt((centerY - pointY) * (centerY - pointY) + (centerX - pointX) * (centerX - pointX));

    // minPower的两个值可以这样取得:
    // safe_read(double, minPower, cheto->mCGF->mCGD->sobase, 0xE9AA78);
    // safe_read(double, minPower_Pad, cheto->mCGF->mCGD->sobase, 0xE9AA78 + 8);
    double minPower[2] = {20.409448818897598, 39.202764812769360};
    return curPower >= minPower[mGP->mIsTableMode ? 1 : 0];
}

double chetoGameFunc::calculateFinalPower_forBall(int number, double power) {
    u_long table_v = table();
    if (!isValidPtr(table_v)) {
        return 0.0;
    }
    chetoCalcBackUp* mBK = mCalc->mBK;
    safe_read(double, minPower, table_v, mCGD->Table__minPower_off);
    safe_read(double, maxPower, table_v, mCGD->Table__maxPower_off);
    double finalPower = minPower + (1.0 - sqrt(1.0 - power)) * (maxPower - minPower);
    if (finalPower == maxPower) {
        double teamPowerBonus = 0.0; // 队伍属性加成
        chetoBkBallPtr ballPtr = mBK->objectAtNumber(number);
        if (ballPtr != nullptr) {
            // 根据球的队伍类型和翻转状态决定使用哪个队伍的属性
            bool useTeam1 = (ballPtr->mTeamType == 0) ? !mGP->mFlipped : mGP->mFlipped;
            teamPowerBonus = useTeam1 ? mBK->mTeam1Properties.getPowerProperty()
                                      : mBK->mTeam2Properties.getPowerProperty();
        }
        return finalPower + teamPowerBonus;
    }

    return finalPower;
}

double chetoGameFunc::safe_atan(double dx, double dy) {
    // dx = pointEndX - pointStartX
    // dy = pointEndY - pointStartY
    if (dx == 0.0) {
        return (dy >= 0.0) ? (M_PI_2) : (M_PI + M_PI_2); // 90度或270度
    }
    double result = atan(dy / dx);
    if (dx < 0.0) {
        return result + M_PI;
    }
    return result;
}

u_long chetoGameFunc::getGlobalClass(char* clzName) {
    u_long (*GetGlobalClass_func)(char*);
    *(u_long *) (&GetGlobalClass_func) = (u_long) (mCGD->sobase + mCGD->getGlobalClass_fun_off);
    return GetGlobalClass_func(clzName);
}

/*
u_long fun_addr = mCGF->getClassFunc(ball, mCGF->mCGD->sobase + 0x2F90FD8);
LOGE("getClassFunc-fun_offset:%p[%s]", fun_addr - mCGF->mCGD->sobase, (char *) (*(u_long *) (mCGF->mCGD->sobase + 0x2F90FD8)));
 LOGE("getClassFunc-fun_offset:%p[%s]", fun_addr - mCGF->mCGD->sobase, (char **) (cheto->mCGF->mCGD->sobase + 0x2F90FD8));
 * */
u_long chetoGameFunc::getClassFunc(u_long a1, u_long funNameOffset) {
    if (a1 != 0) { // 防止某些时候对象没有初始化
        u_long (*getClassFunc_func)(u_long a1, char** a2);// 实际是char**
        *(u_long *) (&getClassFunc_func) = (u_long) (mCGD->sobase + mCGD->getClassFunc_fun_off);
        return getClassFunc_func(a1, reinterpret_cast<char **>(funNameOffset));
    }
    return 0;
}

bool chetoGameFunc::isInGame() {
    u_long mainManager_v = mainManager();
    if (isValidPtr(mainManager_v)) {
        if (mCGD->isInGame_fun_off != 0) {
            bool (*isInGame_func)(u_long);
            *(u_long *) (&isInGame_func) = (u_long) (mCGD->sobase + mCGD->isInGame_fun_off);
            return isInGame_func(mainManager_v);
        }
    }
    return false;
}

int chetoGameFunc::getCurrentStateId() {
    u_long stateManager_v = stateManager();
    if (isValidPtr(stateManager_v)) {
        if (mCGD->getCurrentStateId_fun_off != 0) {
            int (*getCurrentStateId_func)(u_long);
            *(u_long *) (&getCurrentStateId_func) = (u_long) (mCGD->sobase + mCGD->getCurrentStateId_fun_off);
            int ret = getCurrentStateId_func(stateManager_v);
            //RLOGE("getCurrentStateId_func ret:%d", ret);
            return ret;
        }
    }
    return -1;
}

bool chetoGameFunc::isOnGoldenShotGame() {
    u_long gameManager_v = gameManager();
    if (isValidPtr(gameManager_v)) {
        if (mCGD->GameplayManager__gameplayController_off != 0 && mCGD->GameplayManager__gameMode_off != 0) {
            safe_read(u_long, gameplayController, gameManager_v, mCGD->GameplayManager__gameplayController_off);
            safe_read(int, gameMode, gameManager_v, mCGD->GameplayManager__gameMode_off);
            return isValidPtr(gameplayController) && gameMode == 0x10;
        }
    }
    return false;
}

u_long chetoGameFunc::countByEnumeratingWithState(u_long a1, u_long* result) {
    safe_read(u_long, count, a1, sizeof(u_long));
    if (result[0] < count) {
        result[0] = count;
        safe_readex(u_long, result[1], a1, 3 * sizeof(u_long));
        //result[1] = *(u_long *) (a1 + 3 * sizeof(u_long)); // indexOfObject的首地址
        result[2] = a1;
        return count;
    }
    return 0;
}

// 坐标系
Gl_type* chetoGameFunc::convert_sub(Gl_type *result, Gl_type a2, Gl_type a3, Gl_type a4, Gl_type a5, Gl_type a6,
                                   Gl_type a7, Gl_type a8, Gl_type a9) {
    *result = a8 + (Gl_type) ((Gl_type) (a2 * a4) + (Gl_type) (a3 * a6));
    result[1] = a9 + (Gl_type) ((Gl_type) (a2 * a5) + (Gl_type) (a3 * a7));
    return result;
}

void chetoGameFunc::node_sub(Gl_type *Transform_out, Gl_type A0, Gl_type A1, Gl_type A2, Gl_type A3,
                             Gl_type A4, Gl_type A5,
                             Gl_type B0, Gl_type B1, Gl_type B2, Gl_type B3, Gl_type B4,
                             Gl_type B5) {
    *Transform_out = (A0 * B0) + (A1 * B2);
    Transform_out[1] = (A0 * B1) + (A1 * B3);
    Transform_out[2] = (A2 * B0) + (A3 * B2);
    Transform_out[3] = (A2 * B1) + (A3 * B3);
    Transform_out[4] = B4 + ((A4 * B0) + (A5 * B2));
    Transform_out[5] = B5 + ((A4 * B1) + (A5 * B3));
}

void chetoGameFunc::nodeToWorldTransform(Gl_type *Transform, u_long PlaygroundNode) {
    // 从打印来看，实际函数 可能传入tableContainer_v，也可能传入其他
    if (isValidPtr(PlaygroundNode)) {
        // 获取当前节点的变换
        nodeToParentTransform(Transform, PlaygroundNode);
    } else {
        // 初始化为零矩阵
        Transform[0] = 0.0;
        Transform[1] = 0.0;
        Transform[2] = 0.0;
        Transform[3] = 0.0;
        Transform[4] = 0.0;
        Transform[5] = 0.0;
        return;
    }
    // 遍历父节点链
    for (u_long i = *(u_long *) (mCGD->CCNode__parent_off + PlaygroundNode); isValidPtr(i);
         i = *(u_long *) (mCGD->CCNode__parent_off + i)) { // 对应 parent 0xbe0ad8 这个函数
        // 保存当前变换
        Gl_type temp[6];
        temp[0] = Transform[0];
        temp[1] = Transform[1];
        temp[2] = Transform[2];
        temp[3] = Transform[3];
        temp[4] = Transform[4];
        temp[5] = Transform[5];

        // 获取父节点的变换
        Gl_type parent_transform[6] = {0.0};
        nodeToParentTransform(parent_transform, i); // 使用父节点i，而非mPlaygroundNode, 特别注意，carrom中这里传了 mPlaygroundNode

        // 1.000000, 0.000000, -0.000000, 1.000000, 0.000000, 0.000000
//        RLOGE("parent_transform with i: %f, %f, %f, %f, %f, %f",
//              parent_transform[0], parent_transform[1], parent_transform[2],
//              parent_transform[3], parent_transform[4], parent_transform[5]);
//
//        // 使用mPlaygroundNode作为节点再次调用并打印结果
//        Gl_type new_parent_transform[6] = {0.0};
//        nodeToParentTransform(new_parent_transform, PlaygroundNode);
//        RLOGE("parent_transform with PlaygroundNode: %f, %f, %f, %f, %f, %f",
//              new_parent_transform[0], new_parent_transform[1], new_parent_transform[2],
//              new_parent_transform[3], new_parent_transform[4], new_parent_transform[5]);

        // 计算复合变换
        node_sub(
                Transform,
                temp[0], temp[1], temp[2], temp[3], temp[4], temp[5],
                parent_transform[0], parent_transform[1], parent_transform[2],
                parent_transform[3], parent_transform[4], parent_transform[5]
        );
    }
}

void chetoGameFunc::nodeToParentTransform(Gl_type *Transform_out, u_long node_v) {
    Gl_type *_Transform = 0;
    if (!isValidPtr(node_v)) {
        return;
    }
    if (*(unsigned char *) (node_v + mCGD->CCNode__isTransformDirty_off)) {
        // 坐标转换不需要
//        u_long (*nodeToParentTransform_func)(Gl_type *Transform_out, u_long node_v, u_long unused);
//        *(u_long *) (&nodeToParentTransform_func) = (u_long) (mCGD->sobase + 0x12984e0);
//        nodeToParentTransform_func(Transform_out, node_v, 0);
    } else {
        _Transform = (Gl_type *) (node_v + mCGD->CCNode__transform_off);
        if (isValidPtr((u_long) _Transform)) {
            Transform_out[0] = _Transform[0];
            Transform_out[1] = _Transform[1];
            Transform_out[2] = _Transform[2];
            Transform_out[3] = _Transform[3];
            Transform_out[4] = _Transform[4];
            Transform_out[5] = _Transform[5];
        }
    }
}

void chetoGameFunc::convertToWorldSpace(Gl_type *World_positon, u_long PlaygroundNode, Gl_type Table_X, Gl_type Table_Y) {
    Gl_type WorldTransform[6] = {0.0};
    if (isValidPtr(PlaygroundNode)) {
        nodeToWorldTransform(WorldTransform, PlaygroundNode);
    }
    convert_sub(World_positon, Table_X, Table_Y, WorldTransform[0],
               WorldTransform[1], WorldTransform[2], WorldTransform[3], WorldTransform[4],
               WorldTransform[5]);
}

void chetoGameFunc::Table_Positon_2_GL_Position(Gl_type *GL_x, Gl_type *GL_y, double Node_x, double Node_y) {
    u_long playgroundNode_v = playgroundNode();
    if (!isValidPtr(playgroundNode_v)) {
        *GL_x = 0.0f;
        *GL_y = 0.0f;
        return;
    }
    double proportion = 1.7007874;
    if (mGP->mIsTableMode) {
        proportion = 3.26689707;
    }
    Gl_type Table_X = Node_x * proportion;
    Gl_type Table_Y = Node_y * proportion;
    Gl_type World_positon[2] = {0.0, 0.0};
    convertToWorldSpace(World_positon, playgroundNode_v, Table_X, Table_Y);

    *GL_x = World_positon[0];
    *GL_y = World_positon[1];
}

void chetoGameFunc::GL_Positon_2_Screen_Position(Gl_type *Screen_x, Gl_type *Screen_y,
                                                 Gl_type Gl_X, Gl_type Gl_Y,
                                                 double Screen_width, double Screen_height) {
    safe_read(Gl_type, GL_width, mCGD->sobase, mCGD->GL_width_off);
    safe_read(Gl_type, GL_height, mCGD->sobase, mCGD->GL_height_off);

    *Screen_x = Gl_X / GL_width * Screen_width;
    // todo
    /*
在OpenGL到屏幕坐标转换中，通常需要考虑Y轴方向问题：
OpenGL中Y轴通常向上为正
屏幕坐标系中Y轴通常向下为正
根据日志输出分析，目前你的实现假设原点和轴向已经对齐，这在某些情况下是正确的（如使用了正交投影）。  如果发现屏幕上物体位置不准确，可能需要修改Y轴计算：
*Screen_y = Screen_height - (Gl_Y / GL_height * Screen_height);
     * */
    //*Screen_y = (Gl_Y / GL_height * Screen_height);
    *Screen_y = Screen_height - (Gl_Y / GL_height * Screen_height);
//
//    RLOGE("GL_Positon_2_Screen_Position:Gl_X:%f, Gl_Y:%f, GL_width:%f, GL_height:%f, "
//          "Screen_width:%f, Screen_height:%f, Screen_x:%f, Screen_y:%f",
//          Gl_X, Gl_Y, GL_width, GL_height, Screen_width, Screen_height, *Screen_x, *Screen_y);
}

//基于chetoBkBall的实现 -------------------------------------------------------------------------------------------------
// 直接copy carrom的逻辑改写
double chetoGameFunc::getTimeB2Ball_my(chetoBkBallPtr moveBall_v, chetoBkBallPtr ball_v, double time) {
    double dx = ball_v->mPosition[0] - moveBall_v->mPosition[0];
    double dy = ball_v->mPosition[1] - moveBall_v->mPosition[1];
    double vx = ball_v->mVelocity[0] - moveBall_v->mVelocity[0];
    double vy = ball_v->mVelocity[1] - moveBall_v->mVelocity[1];

    double dot2 = 2.0 * (dx * vx + dy * vy);
    if (dot2 >= 0.0) {
        return std::numeric_limits<double>::max(); // 两球在远离
    }

    double v2 = vx * vx + vy * vy;
    double rSum = moveBall_v->mRadius + ball_v->mRadius;
    double d2 = dx * dx + dy * dy - rSum * rSum;
    double discr = 4.0 * v2 * d2;

    if (dot2 * dot2 < discr) {
        return std::numeric_limits<double>::max(); //DBL_MAX 无实根，无碰撞
    }

    double t = (-dot2 - sqrt(dot2 * dot2 - discr)) / (2.0 * v2);
    if (t < 0.0 || t > time + 1.0e-11) {
        return std::numeric_limits<double>::max(); //DBL_MAX 时间非法
    }

    return t;
}

// 直接copy 8 ball的逻辑改写
double chetoGameFunc::getTimeB2Line_my(chetoBkBallPtr moveBall_v,
                                       double pointStartX,
                                       double pointStartY,
                                       double pointEndX,
                                       double pointEndY,
                                       double movingTime_v) {
    double result = std::numeric_limits<double>::max();
    if (!moveBall_v->isMoving()) {
        return result;
    }

    double dx = pointEndX - pointStartX;
    double dy = pointEndY - pointStartY;
    double len = sqrt(dx * dx + dy * dy);
    double vx = moveBall_v->mVelocity[0];
    double vy = moveBall_v->mVelocity[1];
    double ds = dy * vx - dx * vy;

    if (ds == 0.0) {
        return result;
    }

    double invLen = 1.0 / len;
    double r = moveBall_v->mRadius;
    double ry = moveBall_v->mPosition[1] - pointStartY + r * (dx * invLen);
    double rx = moveBall_v->mPosition[0] - pointStartX - r * (dy * invLen);
    double s = (vx * ry - vy * rx) / ds;

    if (s <= 0.0 || s >= 1.0) {
        return result;
    }

    double t = (dx * ry - dy * rx) / ds;
    if (t <= 0.0 || t > movingTime_v + 1.0e-11) {
        return result;
    }

    if (dy * invLen * vx - dx * invLen * vy > 0.0) {
        return result;
    }

    return t;
}

// 直接copy carrom的逻辑改写
double chetoGameFunc::getTimeB2Point_my(chetoBkBallPtr movingBall, double pointX, double pointY, double movingTime_v) {
    double vx = movingBall->mVelocity[0];
    double vy = movingBall->mVelocity[1];
    double dx = pointX - movingBall->mPosition[0];
    double dy = pointY - movingBall->mPosition[1];

    double b = -2.0 * (dx * vx + dy * vy); // Quadratic coefficient b
    double result = std::numeric_limits<double>::max();

    if (b < 0.0) {
        double v2 = vx * vx + vy * vy; // Velocity squared
        double d2 = dx * dx + dy * dy; // Distance squared
        double r2 = movingBall->mRadius * movingBall->mRadius; // Radius squared

        if (d2 - b * b / (4.0 * v2) < r2) {
            double t = (-b - sqrt(b * b - 4.0 * v2 * (d2 - r2))) / (2.0 * v2);
            if (t >= 0.0 && t <= movingTime_v + 1.0e-11) {
                return t;
            }
        }
    }

    return result;
}

void chetoGameFunc::adjustSpinZWithAngle_my(chetoBkBallPtr ball, double angle) {
    //参考 36.4.1 arm64的代码
    if (!ball) {
        return;
    }

    double cosAngle = cos(angle);
    double sinAngle = sin(angle);
    double velocityX = ball->mVelocity[0];
    double velocityY = ball->mVelocity[1];
    double spinZ = ball->mSpin[2];
    double radius = ball->mRadius;

    double proj1 = velocityY * -sinAngle + cosAngle * velocityX;
    proj1 -= spinZ * radius;
    double absProj1 = (proj1 <= 0.0) ? -proj1 : proj1;
    double signProj1 = (proj1 <= 0.0) ? -1.0 : 1.0;

    double proj2 = cosAngle * velocityY + sinAngle * velocityX;
    double absProj2 = (proj2 < 0.0) ? -proj2 : proj2;

    double twistAmount = absProj1 / 2.5;
    double frictionAmount = absProj2 * 0.4;
    double adjustValue = (twistAmount < frictionAmount) ? twistAmount : frictionAmount;

    double newSpinZ = spinZ + adjustValue * signProj1 * 2.5 / radius;  // 更新 spin z
    ball->mSpin[2] = newSpinZ; // 存回 spin z
}

void chetoGameFunc::updateVelocity_ballA_ballB_my(chetoBkBallPtr ballA, chetoBkBallPtr ballB) {
    //参考 36.4.1 arm64的代码
    if (!ballA || !ballB) {
        return;
    }

    // 计算位置差和距离
    double deltaX = ballA->mPosition[0] - ballB->mPosition[0];
    double deltaY = ballA->mPosition[1] - ballB->mPosition[1];
    double sumRadius = ballA->mRadius + ballB->mRadius;
    double distance = sqrt(deltaY * deltaY + deltaX * deltaX);
    double invMassA = 1.0 / ballA->mMass;
    double invMassB = 1.0 / ballB->mMass;
    double penetration = (sumRadius - distance) / distance;
    double totalInvMass = invMassA + invMassB;
    double collisionAngle = atan2(deltaY, deltaX);

    // 调整球A的旋转
    if (ballA->mNumber != 0) {
        adjustSpinZWithAngle_my(ballA, -M_PI_2 - collisionAngle);
    }

    double massRatioA = invMassA / totalInvMass;
    double impulseX = deltaX * penetration;
    double impulseY = deltaY * penetration;
    double massRatioB = invMassB / totalInvMass;

    // 调整球B的旋转
    if (ballB->mNumber != 0) {
        adjustSpinZWithAngle_my(ballB, M_PI_2 - collisionAngle);
    }

    // 调整位置以消除穿透
    ballA->mPosition[0] = impulseX * massRatioA + ballA->mPosition[0];
    ballA->mPosition[1] = impulseY * massRatioA + ballA->mPosition[1];
    ballB->mPosition[0] = ballB->mPosition[0] - impulseX * massRatioB;
    ballB->mPosition[1] = ballB->mPosition[1] - impulseY * massRatioB;

    // 计算速度大小和角度
    double velMagA = sqrt(ballA->mVelocity[1] * ballA->mVelocity[1] + ballA->mVelocity[0] * ballA->mVelocity[0]);
    double velMagB = sqrt(ballB->mVelocity[1] * ballB->mVelocity[1] + ballB->mVelocity[0] * ballB->mVelocity[0]);
    double velAngleA = atan2(ballA->mVelocity[1], ballA->mVelocity[0]) - collisionAngle;
    double velAngleB = atan2(ballB->mVelocity[1], ballB->mVelocity[0]) - collisionAngle;

    // 分解速度到法向和切向分量
    double uA = velMagA * cos(velAngleA);
    double tangA = velMagA * sin(velAngleA);
    double uB = velMagB * cos(velAngleB);
    double tangB = velMagB * sin(velAngleB);

    double massB = ballB->mMass;
    double massA = ballA->mMass;

    // 计算碰撞后的法向速度分量
    double newUA = (uB * (massB + massB) + (massA - massB) * uA) / (massA + massB);
    double newUB = (uB * (massB - massA) + (massA + massA) * uA) / (massA + massB);

    // 重新组合速度向量
    double cosCollision = cos(collisionAngle);
    double perpAngle = collisionAngle + M_PI_2;
    double sinCollision = sin(collisionAngle);

    double newVelAX = tangA * cos(perpAngle) + cosCollision * newUA;
    double newVelAY = tangA * sin(perpAngle) + sinCollision * newUA;
    double newVelBX = tangB * cos(perpAngle) + cosCollision * newUB;
    double newVelBY = tangB * sin(perpAngle) + sinCollision * newUB;

    // 设置新的速度
    ballA->mVelocity[0] = newVelAX;
    ballA->mVelocity[1] = newVelAY;
    ballB->mVelocity[0] = newVelBX;
    ballB->mVelocity[1] = newVelBY;
}

void chetoGameFunc::updateVelocitySpin_BallLine_my(chetoBkBallPtr ball, double angle, double edgeRestitutionFactor) {
    //参考 36.4.1 arm64的代码
    if (!ball) {
        return;
    }

    double cosAngle = cos(angle);
    double sinAngle = sin(angle);
    double negSinAngle = -sinAngle;
    double velocityX = ball->mVelocity[0];
    double velocityY = ball->mVelocity[1];
    double spinZ = ball->mSpin[2];
    double radius = ball->mRadius;

    // 获取球的弹性系数
    double ballRestitution = ball->mBallSettings.mRestitution;

    double projNormal = velocityY * negSinAngle + cosAngle * velocityX;
    double projTangential = cosAngle * velocityY + sinAngle * velocityX;
    double negProjTangential = -projTangential;
    double adjustedProjNormal = projNormal - spinZ * radius;
    double negAdjustedProjNormal = -(projNormal + -spinZ * radius);
    double frictionFactor = projTangential * -0.54 / radius;

    if (adjustedProjNormal >= 0.0) {
        negAdjustedProjNormal = projNormal - spinZ * radius;
    }

    double signAdjusted = (adjustedProjNormal <= 0.0) ? -1.0 : 1.0;
    double negSign = -signAdjusted;
    double projTangentialAbs = (projTangential < 0.0) ? -projTangential : projTangential;
    double frictionAmount = projTangentialAbs * 0.4;
    double twistAmount = negAdjustedProjNormal / 2.5;

    if (twistAmount >= frictionAmount) {
        twistAmount = frictionAmount;
    }

    double adjustValue = twistAmount * negSign;
    double spinX = ball->mSpin[0];
    double spinY = ball->mSpin[1];
    double newSpinX = spinY * negSinAngle + cosAngle * spinX;
    double newSpinY = cosAngle * spinY + sinAngle * spinX;
    double finalSpinX = newSpinX + frictionFactor;
    double finalSpinY = projNormal + adjustValue / 2.5;

    double bounciness = ballRestitution * negProjTangential * edgeRestitutionFactor;

    // 设置新的旋转值
    ball->mSpin[0] = sinAngle * newSpinY + cosAngle * finalSpinX;
    ball->mSpin[1] = cosAngle * newSpinY + negSinAngle * finalSpinX;
    ball->mSpin[2] = spinZ + adjustValue * -2.5 / radius;

    // 设置新的速度值
    ball->mVelocity[0] = sinAngle * bounciness + cosAngle * finalSpinY;
    ball->mVelocity[1] = cosAngle * bounciness + negSinAngle * finalSpinY;
}

void chetoGameFunc::handleRotate_my(chetoBkBallPtr ball_v, double oneLoopTime, double frictionFactor) {
    if (ball_v->isMovingOrSpinning()) {
        double velocityY = ball_v->mVelocity[1];  // v7 = velocity y (0x20)
        double spinX = ball_v->mSpin[0];  // v8 = spin x (0x28)
        double radius = ball_v->mRadius;  // v9 = radius (0x40)
        double spinY = ball_v->mSpin[1];  // v10 = spin y (0x30)
        double velocityX = ball_v->mVelocity[0];  // v11 = velocity x (0x18)
        double spinZ = ball_v->mSpin[2];  // v30 = spin z (0x38)

        double deltaTangential = -(velocityY - spinX * radius);  // v12 = -(vy - spinX * r)
        double deltaNormal = -(velocityX + spinY * radius);  // v13 = -(vx + spinY * r)
        double deltaMag = sqrt(deltaTangential * deltaTangential + deltaNormal * deltaNormal);  // v14
        double scaledMag = deltaMag * 0.00145772595;  // v15 = deltaMag * 0.00145772595

        if (scaledMag > 1.0e-11) {
            double applyTime = (scaledMag >= oneLoopTime) ? oneLoopTime : scaledMag;  // v16 = min(scaledMag, oneLoopTime)
            double adjustFactor = applyTime * 196.0 / deltaMag;  // v17 = applyTime * 196.0 / deltaMag
            double adjustTangential = deltaTangential * adjustFactor;  // v18 = deltaTangential * adjustFactor
            double adjustNormal = deltaNormal * adjustFactor;  // v19 = deltaNormal * adjustFactor
            velocityX += adjustNormal;  // vx += adjustNormal
            velocityY += adjustTangential;  // vy += adjustTangential
            spinX -= adjustTangential * 2.5 / radius;  // spinX -= adjustTangential * 2.5 / r
            spinY += adjustNormal * 2.5 / radius;  // spinY += adjustNormal * 2.5 / r
        }

        if (scaledMag < oneLoopTime) {
            double remainingTime = oneLoopTime - scaledMag;  // v20 = oneLoopTime - scaledMag
            double ballFriction = 0.0;  // v21
            if (ball_v->mBallSettings.mFriction != 0.0) {
                ballFriction = ball_v->mBallSettings.friction();
            }
            double deceleration = remainingTime * (ballFriction * frictionFactor * -980.0) / sqrt(velocityY * velocityY + velocityX * velocityX);  // v24
            double frictionScale = fmax(deceleration + 1.0, 0.0);  // v24 = max(deceleration + 1.0, 0.0)
            velocityY *= frictionScale;  // vy *= frictionScale
            double negVelocityX = -(velocityX * frictionScale);  // v25 = -(vx * frictionScale)
            velocityX *= frictionScale;  // vx *= frictionScale
            spinX = velocityY / radius;  // spinX = vy / r
            spinY = negVelocityX / radius;  // spinY = negVx / r
        }

        ball_v->mVelocity[0] = velocityX;
        ball_v->mVelocity[1] = velocityY;
        ball_v->mSpin[0] = spinX;
        ball_v->mSpin[1] = spinY;

        double spinZDelta = oneLoopTime * 9.8;  // v26 = oneLoopTime * 9.8
        if (ball_v->mNumber) {  // if number != 0
            spinZDelta = oneLoopTime * 9.8 * 0.5;  // v26 *= 0.5
        }
        double spinZMin = fmin(spinZ + spinZDelta, 0.0);  // v27 = min(spinZ + delta, 0.0)
        double spinZMax = fmax(spinZ - spinZDelta, 0.0);  // v28 = max(spinZ - delta, 0.0)
        double newSpinZ = (spinZ <= 0.0) ? spinZMin : spinZMax;  // v28 = (spinZ <= 0) ? min : max
        ball_v->mSpin[2] = newSpinZ;
    }
}

void chetoGameFunc::checkGoal_all_my(chetoCalcBackUp *BK, u_long table_v) {
    if (!BK || !isValidPtr(table_v)) {
        return;
    }

    int shotGoalState = BK->mShotGoalState;
    if (!shotGoalState) {
        chetoBkBallPtr ball_zero = BK->objectAtNumber(0);
        int goalState = checkGoal_my(table_v, ball_zero);
        if (goalState != 0) {
            BK->mShotGoalState = goalState;
            RLOGE("[checkGoal_all_my] ball 0 scored goal in BK: %d", goalState);
            // mGoalCallback 先不管了
        }
    }
}

chetoCollisionPtr chetoGameFunc::findFirstCollision_my(chetoCalcBackUp *BK, u_long table_v, double oneLoopTime) {
    // 检查输入参数
    if (!BK) {
        return nullptr;
    }

    if (!isEqual(oneLoopTime, 0.016)) {
        // RLOGE("findFirstCollision_my: oneLoopTime is not 0.016, but %lf", oneLoopTime);
    }

    chetoCollisionPtr ret = nullptr;
    if (!isValidPtr(table_v)) {
        return nullptr;
    }

    double localLoopTime = oneLoopTime;

    // 遍历所有球，使用 BK 的 mCopyBallMap 和 mCopyCount
    if (BK->mCopyCount > 0) {
        for (int i = 0; i < BK->mCopyCount; ++i) {
            chetoBkBallPtr ball = BK->objectAtIndex(i);
            if (ball && ball->mState == 1) { // 只处理在桌上的球
                chetoCollisionPtr collision_cur = findFirstCollisionBall_timeSliceFraction_my(BK, table_v, ball, localLoopTime);
                if (collision_cur) {
                    // 释放之前的碰撞对象（如果有的话）
                    if (ret) {
                        delete ret;
                        ret = nullptr;
                    }
                    localLoopTime = collision_cur->mTime;
                    ret = collision_cur;
                }
            }
        }
    }

    return ret;
}

chetoCollisionPtr chetoGameFunc::findFirstCollisionBall_timeSliceFraction_my(chetoCalcBackUp* BK, u_long table_v,  chetoBkBallPtr moveBall_v, double remainTime) {
    // 检查输入参数
    if (!BK || !isValidPtr(table_v) || !moveBall_v) {
        return nullptr;
    }

    // 1. 获取 moveBall 的速度分量和状态
    double moveBall_vX = moveBall_v->mVelocity[0];   // 球的X轴速度
    double moveBall_vY = moveBall_v->mVelocity[1];   // 球的Y轴速度
    int moveBallState = moveBall_v->mState;   // 球的状态

    chetoCollisionPtr ret = nullptr;
    double timeB2Ball = 0.0;

    // 2. 球撞球逻辑， 如果多个球都能发生碰撞，ret 只会记录最后一个 timeB2Ball < remainTime 的对象（实际也是最早碰撞的那一个，因为 remainTime 只会缩小，不会变大
    if (moveBallState == 1 && BK->mCopyCount > 0) {
        u_long index = 0;
        u_long allBallCount = BK->mCopyCount;
        do {
            chetoBkBallPtr ball_v = BK->objectAtIndex(index);

            // 只处理在桌上的球且不能是自己
            if (ball_v->mState == 1 && ball_v != moveBall_v) {
                // 计算与当前球发生碰撞的最早时间
                timeB2Ball = getTimeB2Ball_my(moveBall_v, ball_v, remainTime);
                if (timeB2Ball < remainTime) {
                    // 只要发现有比remainTime还早的碰撞，就更新remainTime
                    remainTime = timeB2Ball;// 这里 remainTime 可以理解为找到最小time
                    RLOGE("[ffcb_my]timeB2Ball:%.15f", timeB2Ball);

                    // 计算两球之间的相对速度（欧氏距离的速度）
                    double ball_vX = ball_v->mVelocity[0];
                    double ball_vY = ball_v->mVelocity[1];
                    double ball_deltaX = moveBall_vX - ball_vX;
                    double ball_deltaY = moveBall_vY - ball_vY;
                    double ball_deltaXY = sqrt(ball_deltaY * ball_deltaY + ball_deltaX * ball_deltaX);

                    // 释放之前的碰撞对象
                    if (ret) {
                        delete ret;
                        ret = nullptr;
                    }

                    // 创建新的球-球碰撞对象
                    chetoBallBallCollision* ballBallCollision = new chetoBallBallCollision();
                    ballBallCollision->mTime = timeB2Ball;
                    ballBallCollision->mForce = ball_deltaXY;
                    ballBallCollision->mBallA = moveBall_v;
                    ballBallCollision->mBallB = ball_v;
                    ret = ballBallCollision;
                }
            }
            ++index;
        } while (allBallCount != index);  // 遍历所有球
    }

    // 3. 碰边&碰角部分
    u_long tableShape_v = table_v + mCGD->Table_mTableShape_off;
    u_long vec_begin = *(u_long *)tableShape_v;
    u_long vec_end   = *(u_long *)(tableShape_v + sizeof(u_long));
    u_long shape_size = (vec_end > vec_begin) ? ((vec_end - vec_begin) >> 4) : 0;

    if (shape_size > 1) {
        bool hasCollision = false;
        double ball_deltaXY = 0.0;
        double velocitySquared = moveBall_vX * moveBall_vX + moveBall_vY * moveBall_vY;

        for (u_long i = 0; i < shape_size; ++i) {
            double pointStartX = *(double *)(vec_begin + i * 16);
            double pointStartY = *(double *)(vec_begin + i * 16 + 8);
            u_long nextIndex = (i + 1 < shape_size) ? (i + 1) : 0;
            double pointEndX = *(double *)(vec_begin + nextIndex * 16);
            double pointEndY = *(double *)(vec_begin + nextIndex * 16 + 8);

            // ----------- 检查球碰边 -----------
            double timeB2Line = getTimeB2Line_my(moveBall_v, pointStartX, pointStartY, pointEndX, pointEndY, remainTime);
            if (timeB2Line < remainTime) {
                remainTime = timeB2Line;
                RLOGE("[ffcb_my]timeB2Line:%.15f", timeB2Line);
                if (!hasCollision) {
                    // 只在首次碰撞发生时计算
                    ball_deltaXY = sqrt(velocitySquared);
                }
                double lineAngle = -safe_atan(pointEndX - pointStartX, pointEndY - pointStartY);

                // 释放之前的碰撞对象
                if (ret) {
                    delete ret;
                    ret = nullptr;
                }

                // 创建新的球-线碰撞对象
                chetoBallLineCollision* ballLineCollision = new chetoBallLineCollision();
                ballLineCollision->mTime = timeB2Line;
                ballLineCollision->mForce = ball_deltaXY;
                ballLineCollision->mBall = moveBall_v;
                ballLineCollision->mAngle = lineAngle;
                ballLineCollision->mPointA[0] = pointStartX;
                ballLineCollision->mPointA[1] = pointStartY;
                ballLineCollision->mPointB[0] = pointEndX;
                ballLineCollision->mPointB[1] = pointEndY;
                ret = ballLineCollision;
                hasCollision = true;
            }

            // ----------- 检查球碰角点 -----------
            double timeB2Point = getTimeB2Point_my(moveBall_v, pointStartX, pointStartY, remainTime);
            if (timeB2Point < remainTime) {
                remainTime = timeB2Point;
                RLOGE("[ffcb_my]timeB2Point:%.15f", timeB2Point);
                if (!hasCollision) {
                    // 只在首次碰撞发生时计算
                    ball_deltaXY = sqrt(velocitySquared);
                }

                // 释放之前的碰撞对象
                if (ret) {
                    delete ret;
                    ret = nullptr;
                }

                // 创建新的球-点碰撞对象
                chetoBallPointCollision* ballPointCollision = new chetoBallPointCollision();
                ballPointCollision->mTime = timeB2Point;
                ballPointCollision->mForce = ball_deltaXY;
                ballPointCollision->mBall = moveBall_v;
                ballPointCollision->mPoint[0] = pointStartX;
                ballPointCollision->mPoint[1] = pointStartY;
                ret = ballPointCollision;
                hasCollision = true;
            }
        }
    }

    // 注意：返回的 chetoCollisionPtr 对象需要调用者负责释放内存
    return ret;
}

void chetoGameFunc::handleCollision_easy_my(u_long table_v, chetoCollisionPtr collision) {
    if (!collision) {
        return;
    }

    double collisionTime = collision->mTime;

    // 不需要时间戳也不影响
     double currentTime = collisionTime + (double)(cc_get_monotonic_time_ns() / 1000000ULL);
    collision->mTime = currentTime;

    if (collision->mType == Collision_BallBall) {
        // BallBallCollision 结构体
        chetoBallBallCollision* ballBallCollision = static_cast<chetoBallBallCollision*>(collision);
        chetoBkBallPtr ballA_v = ballBallCollision->mBallA;
        chetoBkBallPtr ballB_v = ballBallCollision->mBallB;

        updateVelocity_ballA_ballB_my(ballA_v, ballB_v);
        return;
    }

    if (collision->mType == Collision_BallLine) {
        // BallLineCollision 结构体
        chetoBallLineCollision* ballLineCollision = static_cast<chetoBallLineCollision*>(collision);
        chetoBkBallPtr ball_v = ballLineCollision->mBall;
        double lineAngle = ballLineCollision->mAngle;

        double edgeRestitution = 0.0;  // v23
        safe_read(u_long, tableSettings_v, table_v, mCGD->Table_mTableSettings_off);
        if (isValidPtr(tableSettings_v)) {
            safe_readex(double, edgeRestitution, tableSettings_v, mCGD->SoccerTableSettings_mEdgeRestitutionFactor_off);
        }

        updateVelocitySpin_BallLine_my(ball_v, lineAngle, edgeRestitution);

        double velMag = sqrt(ball_v->mVelocity[1] * ball_v->mVelocity[1] + ball_v->mVelocity[0] * ball_v->mVelocity[0]);
        if (velMag > 500.0) {
            double velX = ball_v->mVelocity[0];
            double velY = ball_v->mVelocity[1];
            double invMag = 1.0 / velMag;
            ball_v->mVelocity[0] = velX * invMag * 150.0;
            ball_v->mVelocity[1] = velY * invMag * 150.0;
        }

        if (ball_v->mNumber == 0) { // 只处理小球，编号为0
            int goalState = checkGoal_my(table_v, ball_v);
            if (goalState != 0) {
                double velMagAfter = sqrt(ball_v->mVelocity[1] * ball_v->mVelocity[1] + ball_v->mVelocity[0] * ball_v->mVelocity[0]);
                double capSpeed = 50.0;
                if (isOnGoldenShotGame()) {
                    capSpeed = 45.0;
                }
                if (velMagAfter > capSpeed) {
                    double velX = ball_v->mVelocity[0];
                    double velY = ball_v->mVelocity[1];
                    double invMagAfter = 1.0 / velMagAfter;
                    ball_v->mVelocity[0] = velX * invMagAfter * capSpeed;
                    ball_v->mVelocity[1] = velY * invMagAfter * capSpeed;
                }
                ball_v->mSpin[0] *= 0.25;
                ball_v->mSpin[1] *= 0.25;
                ball_v->mSpin[2] *= 0.25;
            }
        }

        return;
    }

    if (collision->mType == Collision_BallPoint) {
        // BallPointCollision 结构体
        chetoBallPointCollision* ballPointCollision = static_cast<chetoBallPointCollision*>(collision);
        chetoBkBallPtr ball_v = ballPointCollision->mBall;
        double pointX = ballPointCollision->mPoint[0];
        double pointY = ballPointCollision->mPoint[1];

        if (!ball_v) {
            return;
        }

        double angle = -safe_atan(pointY - ball_v->mPosition[1], -(pointX - ball_v->mPosition[0]));
        double edgeRestitution = 0.0;  // v50
        safe_read(u_long, tableSettings_v, table_v, mCGD->Table_mTableSettings_off);
        if (isValidPtr(tableSettings_v)) {
            safe_readex(double, edgeRestitution, tableSettings_v, mCGD->SoccerTableSettings_mEdgeRestitutionFactor_off);
        }

        updateVelocitySpin_BallLine_my(ball_v, angle, edgeRestitution);
        return;
    }
}

/*
 * checkGoal_my - 基于 chetoBkBallPtr 的进球检测函数
 * 1.只计算小球，大球就算进了球门，也是0
 * 2.返回1，表示进了左边球门，返回2表示进了右边球门，返回0表示没有进球，
 * 3.lucky shot也是一样，它只有右边门，进球返回2，进的是右边球门，
 * 结论，如果要判断，只有返回2的情况才是我方进了正确球门，
 * */
int chetoGameFunc::checkGoal_my(u_long table_v, chetoBkBallPtr ball_v) {
    if (!ball_v || !isValidPtr(table_v)) {
        return 0;
    }

    // 获取 SoccerTableSettings
    safe_read(u_long, soccerTableSettings_v, table_v, mCGD->Table_mTableSettings_off)
    double halfScoreHeight = 0.0;
    if (isValidPtr(soccerTableSettings_v)) {
        safe_read(double, scoreHeight_v, soccerTableSettings_v, mCGD->SoccerTableSettings_mScoreHeight_off)
        halfScoreHeight =scoreHeight_v * 0.5;
    }

    // 获取球的Y坐标
    double ballY = ball_v->mPosition[1];
    if (ballY <= -halfScoreHeight || ballY >= halfScoreHeight) {
        return 0;
    }

    // 获取球的半径并检查是否为小球
    double ballRadius = ball_v->mRadius;
    double effectiveRadius = (ballRadius <= 3.9000001) ? ballRadius : 0.0;  // 小球半径是 3.900000

    // 获取球的X坐标
    double ballX = ball_v->mPosition[0];
    double ballXPlusRadius = ballX + effectiveRadius;
    safe_read(double, scoreLineValue, soccerTableSettings_v, mCGD->SoccerTableSettings_mScoreLine_off)

    if (ballXPlusRadius >= -scoreLineValue) {
        double ballXMinusRadius = ballX - effectiveRadius;
        if (ballXMinusRadius <= scoreLineValue) {
            return 0;
        }
        // ballX - effectiveRadius > scoreLine，检查翻转状态
        safe_read(bool, mFlipped, table_v, mCGD->Table_mFlipped_off);
        if (mFlipped) {
            return 1;
        } else {
            return 2;
        }
    } else {
        // ballX + effectiveRadius < -scoreLine
        safe_read(bool, mFlipped, table_v, mCGD->Table_mFlipped_off);
        if (mFlipped) {
            return 2;
        } else {
            return 1;
        }
    }
}

bool chetoGameFunc::rotateBalls_visualRequired_my(chetoCalcBackUp* BK, u_long table_v, double oneLoopTime, bool isSpin) {
    // 检查输入参数
    if (!BK || BK->mCopyCount <= 0) {
        return false;
    }

    bool ret = false;  // ret

    for (int i = 0; i < BK->mCopyCount; ++i) {
        chetoBkBallPtr ball_v = BK->objectAtIndex(i);
        if (ball_v && ball_v->onTable()) {
            if (isSpin && (ball_v->mSpin[0] != 0.0 || ball_v->mSpin[1] != 0.0 || ball_v->mSpin[2] != 0.0)) {
                // applyVisualRotation 是一个旋转的视觉特效，不加就没特效而已
                ret = true;
            }
            double friction = 0.0;
            safe_read(u_long, tableSettings_v, table_v, mCGD->Table_mTableSettings_off);
            if (isValidPtr(tableSettings_v)) {
                safe_readex(double, friction, tableSettings_v, mCGD->SoccerTableSettings_mFrictionFactor_off);
            }

            handleRotate_my(ball_v, oneLoopTime, friction);
        }
    }

    return ret;
}

bool chetoGameFunc::process_visualsRequired_my(chetoCalcBackUp* BK, u_long table_v, double oneLoopTime,
                                               bool isSpin, std::function<void(chetoBkBallPtr)> callback) {
    bool isMove = false;  // isMove
    double remainTime = oneLoopTime;  // remainTime
    if (oneLoopTime <= 1.0e-11) {
        return false;
    }

    do {
        chetoCollisionPtr collisionPtr = findFirstCollision_my(BK, table_v, remainTime);

        // 模拟自实现的球移动和碰撞处理逻辑
        double moveTime = remainTime;  // moveTime
        if (collisionPtr) {
            moveTime = collisionPtr->mTime;
        }

        for (int i = 0; i < BK->mCopyCount; ++i) {
            chetoBkBallPtr ball_v = BK->objectAtIndex(i);
            if (ball_v && ball_v->mState == 1) { // 只处理在桌上的球
                bool isRotating;
                if (isSpin) {
                    isRotating = ball_v->isMovingOrSpinning();
                } else {
                    isRotating = ball_v->isMoving();
                }
                if (isRotating) {
                    ball_v->move(moveTime);  // 自实现移动
                    if (moveTime != oneLoopTime && callback) {// 当运动时间小于oneLoopTime，我认为它一定是碰撞了
                            callback(ball_v);
                    }
                    isMove = true;
                } else {
                    ball_v->stop();  // 自实现停止
                }
            }
        }

        // 使用自实现的碰撞处理
        if (collisionPtr) {
            handleCollision_easy_my(table_v, collisionPtr);
        }

        // 释放碰撞对象
        if (collisionPtr) {
            delete collisionPtr;
            collisionPtr = nullptr;
        }

        checkGoal_all_my(BK, table_v);

        remainTime = remainTime - moveTime;
    } while (remainTime > 1.0e-11);

    // 使用自实现的旋转处理
    bool hasVisual_my = rotateBalls_visualRequired_my(BK, table_v, oneLoopTime, isSpin);
    return (hasVisual_my || isMove);
}

double chetoGameFunc::cc_time(u_long collision) {
    if (isValidPtr(collision)) {
        safe_read(double, time_v, collision, mCGD->Collision_mTime_off);
        return time_v;
    }
    return 0;
}

void chetoGameFunc::cc_setTime(u_long collision, double time) {
    if (isValidPtr(collision)) {
        // 直接写入时间
        *(double *)(collision + mCGD->Collision_mTime_off) = time;
    }
}

u_long chetoGameFunc::cc_count(u_long a1) {
    safe_read(u_long, ret, a1, sizeof(u_long));
    return ret;
}

u_long chetoGameFunc::cc_objectAtIndex(u_long a1, u_long index) {
    if (isValidPtr(a1)) {
        safe_read(u_long, count, a1, sizeof(u_long));
        if (count > index) {// count
            // return *(u_long *)(*(u_long *)(a1 + 3 * sizeof(u_long)) + 4 * index);
            safe_read(u_long, base_addr, a1, 3 * sizeof(u_long));
            safe_read(u_long, result, base_addr, sizeof(u_long) * index);
            return result;
        }
    }
    return 0;
}

bool chetoGameFunc::cc_isMoving(u_long ball) {
    if (isValidPtr(ball)) {
        safe_read(double, velocityX, ball, mCGD->Ball_velocity_off);
        safe_read(double, velocityY, ball, mCGD->Ball_velocity_off + 8);

        bool isMovingInX = (velocityX != 0.0);
        bool isMovingInY = (velocityY != 0.0);

        return isMovingInX || isMovingInY;
    }
    return false;
}

bool chetoGameFunc::cc_isMovingOrSpinning(u_long ball) {
    if (!isValidPtr(ball)) {
        return false;
    }

    safe_read(double, velocityX, ball, mCGD->Ball_velocity_off);      // 0x18
    safe_read(double, velocityY, ball, mCGD->Ball_velocity_off + 8);  // 0x20

    safe_read(double, spinX, ball, mCGD->Ball_spin_off);        // 0x28
    safe_read(double, spinY, ball, mCGD->Ball_spin_off + 8);    // 0x30
    safe_read(double, spinZ, ball, mCGD->Ball_spin_off + 16);   // 0x38

    // 如果球的速度和前两个自旋方向都为0
    if (velocityX == 0.0 &&
        velocityY == 0.0 &&
        spinX == 0.0 &&
        spinY == 0.0 &&
        spinZ == 0.0) {
        return false;
    }

    // 任一速度或前两个自旋分量不为0，即认为球在运动
    return true;
}

void chetoGameFunc::cc_move(u_long ball_v, double moveTime) {
    // 参考arm32 36.4.1
    double vx = *(double *) (ball_v + mCGD->Ball_velocity_off);  // v2 = velocity x (0x18)
    if (vx != 0.0) {
        double px = *(double *) (ball_v + mCGD->Ball_position_off);  // v3 = position x (0x08)
        double py = *(double *) (ball_v + mCGD->Ball_position_off + 8) + *(double *) (ball_v + mCGD->Ball_velocity_off + 8) * moveTime;  // v4 = py (0x10) + vy (0x20) * time
        *(char *) (ball_v + mCGD->Ball_modified_off) = 1;  // modified = 1 (0x60)
        *(double *) (ball_v + mCGD->Ball_position_off) = px + vx * moveTime;  // px += vx * time
        *(double *) (ball_v + mCGD->Ball_position_off + 8) = py;  // py = v4
    }
}

void chetoGameFunc::cc_stop(u_long ball_v) {
    // 参考arm32 36.4.1
    *(double *)(ball_v + mCGD->Ball_velocity_off) = 0.0;
    *(double *)(ball_v + mCGD->Ball_velocity_off + 8) = 0.0;
    *(double *)(ball_v + mCGD->Ball_spin_off) = 0.0;
    *(double *)(ball_v + mCGD->Ball_spin_off + 8) = 0.0;
    *(double *)(ball_v + mCGD->Ball_spin_off + 0x10) = 0.0;
    // 先不管 visualSettings
}

void chetoGameFunc::cc_ballPositionInPoints(Gl_type *World_positon, u_long table_v, u_long ball) {
    double ballPositionX = *(double *)(ball + mCGD->Ball_position_off);
    double ballPositionY = *(double *)(ball + mCGD->Ball_position_off + 8);
    int number = *(int *)(ball + mCGD->Ball_number_off);
    safe_read(int, key, mCGD->sobase, mCGD->isTableMode_off)
    u_long playgroundNode_v = playgroundNode();
    if (isValidPtr(playgroundNode_v)) {
        double proportion = 1.7007874;
        if (key == 1) {
            proportion = 3.26689707;
        }
        Gl_type Table_X = ballPositionX * proportion;
        Gl_type Table_Y = ballPositionY * proportion;
        convertToWorldSpace(World_positon, playgroundNode_v, Table_X, Table_Y);
    } else {
        World_positon[0] = 0.0;
        World_positon[1] = 0.0;
    }
    Gl_type Screen_position[2] = {0.0};
    GL_Positon_2_Screen_Position(&Screen_position[0], &Screen_position[1],
                                 World_positon[0], World_positon[1],
                                 mCalc->mWidth,mCalc->mHeight);
//    RLOGE("cc_ballPositionInPoints:ballPosition[%d]:[%f--%f], key:%d, World_positon:[%f--%f], Screen_position:[%f--%f]",
//          number, ballPositionX, ballPositionY, key, World_positon[0], World_positon[1], Screen_position[0], Screen_position[1]);
}

bool chetoGameFunc::cc_onTable(u_long ball) {
    safe_read(int, state, ball, mCGD->Ball_state_off);
    return state == 1;
}

double chetoGameFunc::cc_getTimeB2Ball( u_long moveBall_v, u_long ball_v, double time) {
    chetoBkBallPtr chetoMoveBallPtr = new chetoBkBall(mCalc,  moveBall_v);
    chetoBkBallPtr chetoBallPtr = new chetoBkBall(mCalc, ball_v);
    double my_ret = getTimeB2Ball_my(chetoMoveBallPtr, chetoBallPtr, time);
    delete chetoMoveBallPtr;
    delete chetoBallPtr;
    return my_ret;
}

double chetoGameFunc::cc_getTimeB2Line(u_long moveBall_v, double pointStartX, double pointStartY,
                         double pointEndX, double pointEndY, double movingTime_v) {
    chetoBkBallPtr chetoMoveBallPtr = new chetoBkBall(mCalc, moveBall_v);
    double my_ret = cheto->mCGF->getTimeB2Line_my(chetoMoveBallPtr, pointStartX, pointStartY, pointEndX, pointEndY, movingTime_v);
    delete chetoMoveBallPtr;
    return my_ret;
}

double chetoGameFunc::cc_getTimeB2Point(u_long moveBall_v, double pointX, double pointY, double movingTime_v) {
    chetoBkBallPtr chetoMoveBallPtr = new chetoBkBall(mCalc, moveBall_v);
    double my_ret = cheto->mCGF->getTimeB2Point_my(chetoMoveBallPtr, pointX, pointY, movingTime_v);
    delete chetoMoveBallPtr;
    return my_ret;
}

u_long chetoGameFunc::cc_findFirstCollision(double oneLoopTime) {
    if (!isEqual(oneLoopTime, 0.016)) {
       // RLOGE("cc_findFirstCollision: oneLoopTime is not 0.016, but %lf", oneLoopTime);
    }
    u_long ret = 0;
    u_long table_v = table();
    safe_read(u_long, balls_v, table_v, mCGD->Table_mBalls_off)
    u_long v20[16] = {0};
    double localLoopTime = oneLoopTime;
    u_long count = countByEnumeratingWithState(balls_v, v20);
    if (count) {
        do {
            for (int i = 0; i < count; ++i) {
                safe_read(u_long, ball, v20[1], sizeof(u_long) * i);
                if (!isValidPtr(ball)) {
                    return false;
                }
                if (cc_onTable(ball)) {
                   u_long collision_cur = cc_findFirstCollisionBall_timeSliceFraction(table_v, ball, localLoopTime);// 第二个参数没用
                   if (collision_cur) {
                       localLoopTime = cc_time(collision_cur);
                       ret = collision_cur;
                   }
                }
            }
            count = countByEnumeratingWithState(balls_v, v20);
        } while (count);
    }
    return ret;
}


 /**
 * @brief 计算指定球在本时间片内首次与其它物体（球、桌边、角点）的碰撞，并返回碰撞事件对象
 *
 * 该函数用于模拟球体在桌面运动时，查找它在本轮可用运动时间内最先发生的碰撞事件。具体逻辑为：
 *
 * 1. 首先检测该球与桌面上所有其它活动球的碰撞，若发生，则记录碰撞事件并缩短剩余时间为这次碰撞的时间点；
 * 2. 然后依次检测该球与桌面所有边界线的碰撞，若发生更早的碰撞，同样记录事件并进一步缩短剩余时间；
 * 3. 最后检测该球与桌面所有角点的碰撞，若时间更早也进行更新。
 *
 * 整个过程中，每发现一次更早的碰撞，都会更新“最早碰撞事件”及剩余时间。函数结束时，返回这一次最近发生的碰撞事件对象指针（可为球-球碰撞、球-边碰撞、或球-点碰撞），如果没有任何碰撞，返回0。
 *
 * @param table_v    当前桌面对象指针
 * @param moveBall_v 待检测运动球对象指针
 * @param remainTime 可用运动剩余时间
 * @return           首次碰撞事件对象的指针，无碰撞则为0
 */
u_long chetoGameFunc::cc_findFirstCollisionBall_timeSliceFraction(u_long table_v, u_long moveBall_v, double remainTime) {
    // 1. 获取 moveBall 的速度分量和状态
    double moveBall_vX = *(double*)(moveBall_v + mCGD->Ball_velocity_off);      // 球的X轴速度
    double moveBall_vY = *(double*)(moveBall_v + mCGD->Ball_velocity_off + 8);  // 球的Y轴速度
    int moveBallState = *(int*)(moveBall_v + mCGD->Ball_state_off);             // 球的状态

    // 2. 获取球列表指针
    u_long balls_v = *(u_long*)(table_v + mCGD->Table_mBalls_off);

    // 3. 获取 balls 的 count 和 objectAtIndex 的函数指针（提前缓存，提升效率）
    // funOffset:count, (IDA)funAddr:0x11b6438
//    u_long (*balls_count_fun)(u_long balls_v, char** a2);
//    *(u_long *) (&balls_count_fun) = getClassFunc(balls_v, mCGD->sobase + 0x18B5714);
    u_long allBallCount = cc_count(balls_v); // 获取当前桌面所有球数量

    // funOffset:objectAtIndex:, (IDA)funAddr:0x11b6448
//    u_long (*balls_objectAtIndex_fun)(u_long balls_v, char**a2, int index);
//    *(u_long *) (&balls_objectAtIndex_fun) = getClassFunc(balls_v, mCGD->sobase + 0x18B5A0C);

#if defined(__LP64__)
    u_long of_getBallBallCollision_ballB_time_force_ = 0x259B1D8;
    u_long of_getBallLineCollision_angle_time_force_pointA_pointB = 0x259B1E8;
    u_long of_getBallPointCollision_point_time_force = 0x259B1F8;
#else
     u_long of_getBallBallCollision_ballB_time_force_ = 0x18B5B3C;
     u_long of_getBallLineCollision_angle_time_force_pointA_pointB = 0x18B5B44;
     u_long of_getBallPointCollision_point_time_force = 0x18B5B4C;
#endif

    // 4.1 获取 BallBallCollision 类型和 getBallBallCollision_ballB_time_force 方法
    u_long type_BallBallCollision = getGlobalClass((char*)"BallBallCollision");
    u_long (*getBallBallCollision_ballB_time_force)(u_long type_BallBallCollision, char **a2, u_long moveBall, u_long ball, double time, double ballV_deltaXY);
    *(u_long *) (&getBallBallCollision_ballB_time_force) = getClassFunc(type_BallBallCollision, mCGD->sobase + of_getBallBallCollision_ballB_time_force_);

    // 4.2 获取 BallLineCollision 类型和 getBallLineCollision_angle_time_force_pointA_pointB 方法
    u_long type_BallLineCollision = getGlobalClass((char*)"BallLineCollision");
    u_long (*getBallLineCollision_angle_time_force_pointA_pointB)(u_long type_BallLineCollision, char **a2, u_long moveBall,
                                                                  double lineAngle,
                                                                  double lineTime,
                                                                  double ballV_deltaXY,
                                                                  double pointStartX, double pointStartY,
                                                                  double pointEndX, double pointEndY);
    *(u_long *) (&getBallLineCollision_angle_time_force_pointA_pointB) = getClassFunc(type_BallLineCollision, mCGD->sobase + of_getBallLineCollision_angle_time_force_pointA_pointB);

    // 4.3 获取 BallPointCollision 类型和 getBallPointCollision_point_time_force 方法
    u_long type_BallPointCollision = getGlobalClass((char*)"BallPointCollision");
    u_long (*getBallPointCollision_point_time_force)(u_long type_BallPointCollision, char **a2, u_long moveBall,
                                                     double pointX, double pointY,
                                                     double time, double ballV_deltaXY);
    *(u_long *) (&getBallPointCollision_point_time_force) = getClassFunc(type_BallPointCollision, mCGD->sobase + of_getBallPointCollision_point_time_force);


    u_long ret = 0;
    double timeB2Ball = 0.0;

    // 5. 球撞球逻辑， 如果多个球都能发生碰撞，ret 只会记录最后一个 timeB2Ball < remainTime 的对象（实际也是最早碰撞的那一个，因为 remainTime 只会缩小，不会变大
    if (1 == moveBallState && allBallCount != 0) {    // 如果当前球有效并且有其他球
        u_long index = 0;
        do {
            // 获取第index个球的指针
            u_long ball_v = cc_objectAtIndex(balls_v, index);
            int ballState = *(int*)(ball_v + mCGD->Ball_state_off);

            // 只处理在桌上的球且不能是自己
            if (ballState == 1 && ball_v != moveBall_v) {
                // 计算与当前球发生碰撞的最早时间
                timeB2Ball = cc_getTimeB2Ball(moveBall_v, ball_v, remainTime);
                if (timeB2Ball < remainTime) {
                    // 只要发现有比remainTime还早的碰撞，就更新remainTime
                    remainTime = timeB2Ball;// 这里 remainTime 可以理解为找到最小time
                    RLOGE("[ffcb]timeB2Ball:%.15f", timeB2Ball);

                    // 计算两球之间的相对速度（欧氏距离的速度）
                    double ball_vX = *(double*)(ball_v + mCGD->Ball_velocity_off);
                    double ball_vY = *(double*)(ball_v + mCGD->Ball_velocity_off + 8);
                    double ball_deltaX = moveBall_vX - ball_vX;
                    double ball_deltaY = moveBall_vY - ball_vY;
                    double ball_deltaXY = sqrt(ball_deltaY * ball_deltaY + ball_deltaX * ball_deltaX);

                    // 生成并返回这一次碰撞的碰撞事件对象（注意：只会保留最后一次满足条件的球的事件对象,最小time）
                    ret = getBallBallCollision_ballB_time_force(type_BallBallCollision, nullptr,
                                                                moveBall_v, ball_v, timeB2Ball, ball_deltaXY);
                }
            }
            ++index;
        } while (allBallCount != index);  // 遍历所有球
    }

    // -------------- 碰边&碰角部分 ----------------
    u_long tableShape_v = table_v + mCGD->Table_mTableShape_off;
    u_long vec_begin = *(u_long *)tableShape_v;
    u_long vec_end   = *(u_long *)(tableShape_v + sizeof(u_long));
    u_long shape_size = (vec_end > vec_begin) ? ((vec_end - vec_begin) >> 4) : 0;

    if (shape_size > 1) {
        bool hasCollision = false; // 对应IDA的v29
        double ball_deltaXY = 0.0;
        double velocitySquared = moveBall_vX * moveBall_vX + moveBall_vY * moveBall_vY;

        u_long i = 0;
        do {
            double pointStartX = *(double *)(vec_begin + i * 16);
            double pointStartY = *(double *)(vec_begin + i * 16 + 8);
            u_long nextIndex = (i + 1 < shape_size) ? (i + 1) : 0;
            double pointEndX = *(double *)(vec_begin + nextIndex * 16);
            double pointEndY = *(double *)(vec_begin + nextIndex * 16 + 8);

            // ----------- 检查球碰边 -----------
            double timeB2Line = cc_getTimeB2Line(moveBall_v, pointStartX, pointStartY, pointEndX, pointEndY, remainTime);
            if (timeB2Line < remainTime) {
                remainTime = timeB2Line;
                RLOGE("[ffcb]timeB2Line:%.15f", timeB2Line);
                if (!hasCollision) {
                    // 只在首次碰撞发生时计算
                    ball_deltaXY = sqrt(velocitySquared);
                }
                double lineAngle = -safe_atan(pointEndX - pointStartX, pointEndY - pointStartY);
                ret = getBallLineCollision_angle_time_force_pointA_pointB(
                        type_BallLineCollision, nullptr, moveBall_v,
                        lineAngle, timeB2Line, ball_deltaXY,
                        pointStartX, pointStartY, pointEndX, pointEndY);
                hasCollision = true;
            }

            // ----------- 检查球碰角点 -----------
            double timeB2Point = cc_getTimeB2Point(moveBall_v, pointStartX, pointStartY, remainTime);
            if (timeB2Point < remainTime) {
                remainTime = timeB2Point;
                RLOGE("[ffcb]timeB2Point:%.15f", timeB2Point);
                if (!hasCollision) {
                    // 只在首次碰撞发生时计算
                    ball_deltaXY = sqrt(velocitySquared);
                }
                ret = getBallPointCollision_point_time_force(
                        type_BallPointCollision, nullptr, moveBall_v,
                        pointStartX, pointStartY, timeB2Point, ball_deltaXY);
                hasCollision = true;
            }

            ++i;
        } while (i < shape_size);
    }

    return ret;
}

long long chetoGameFunc::cc_get_monotonic_time_ns() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    // Return total nanoseconds: tv_sec * 1e9 + tv_nsec
    return static_cast<long long>(ts.tv_nsec) + 1000000000LL * ts.tv_sec;
}

void chetoGameFunc::cc_adjustSpinZWithAngle(u_long ball, double angle) {
    // 参考 36.4.1 arm64的代码
    double cosAngle = cos(angle);
    double sinAngle = sin(angle);
    double velocityX = *(double *)(ball + mCGD->Ball_velocity_off);
    double velocityY = *(double *)(ball + mCGD->Ball_velocity_off + 8);
    double spinZ = *(double *)(ball + mCGD->Ball_spin_off + 0x10);
    double radius = *(double *)(ball + mCGD->Ball_radius_off);

    double proj1 = velocityY * -sinAngle + cosAngle * velocityX;
    proj1 -= spinZ * radius;
    double absProj1 = (proj1 <= 0.0) ? -proj1 : proj1;
    double signProj1 = (proj1 <= 0.0) ? -1.0 : 1.0;

    double proj2 = cosAngle * velocityY + sinAngle * velocityX;
    double absProj2 = (proj2 < 0.0) ? -proj2 : proj2;

    double twistAmount = absProj1 / 2.5;
    double frictionAmount = absProj2 * 0.4;
    double adjustValue = (twistAmount < frictionAmount) ? twistAmount : frictionAmount;

    double newSpinZ = spinZ + adjustValue * signProj1 * 2.5 / radius;  // 更新 spin z
    *(double *)(ball + mCGD->Ball_spin_off + 0x10) = newSpinZ;  // 存回 spin z
}

bool chetoGameFunc::cc_isKindOfClass(u_long obj, u_long clssObj) {
    u_long cls;
    for (cls = *(u_long *) obj;; cls = *(u_long *) (cls + sizeof(u_long))) {
        if (cls == clssObj) {
            return true;
        }
        if (**(u_long **) cls == cls) {
            break;
        }
    }
    return false;
}

void chetoGameFunc::cc_updateVelocity_ballA_ballB(u_long ballA, u_long ballB) {
    //参考 36.4.1 arm64的代码
    double deltaX = *(double *)(ballA + mCGD->Ball_position_off) - *(double *)(ballB + mCGD->Ball_position_off);
    double deltaY = *(double *)(ballA + mCGD->Ball_position_off + 8) - *(double *)(ballB + mCGD->Ball_position_off + 8);
    double sumRadius = *(double *)(ballA + mCGD->Ball_radius_off) + *(double *)(ballB + mCGD->Ball_radius_off);
    double distance = sqrt(deltaY * deltaY + deltaX * deltaX);
    double invMassA = 1.0 / *(double *)(ballA + mCGD->Ball_mass_off);
    double invMassB = 1.0 / *(double *)(ballB + mCGD->Ball_mass_off);
    double penetration = (sumRadius - distance) / distance;
    double totalInvMass = invMassA + invMassB;
    double collisionAngle = atan2(deltaY, deltaX);

    if (*(int *)(ballA + mCGD->Ball_number_off)) {
        cc_adjustSpinZWithAngle(ballA, -M_PI_2 - collisionAngle);
    }

    double massRatioA = invMassA / totalInvMass;
    double impulseX = deltaX * penetration;
    double impulseY = deltaY * penetration;
    double massRatioB = invMassB / totalInvMass;

    if (*(int *)(ballB + mCGD->Ball_number_off)) {
        cc_adjustSpinZWithAngle(ballB, M_PI_2 - collisionAngle);
    }

    *(double *)(ballA + mCGD->Ball_position_off) = impulseX * massRatioA + *(double *)(ballA + mCGD->Ball_position_off);  // v18 = impulseY * massRatioA + velA.y, 但伪代码中是 posA.x = impulseX * massRatioA + posA.x
    *(double *)(ballA + mCGD->Ball_position_off + 8) = impulseY * massRatioA + *(double *)(ballA + mCGD->Ball_position_off + 8);
    *(double *)(ballB + mCGD->Ball_position_off) = *(double *)(ballB + mCGD->Ball_position_off) - impulseX * massRatioB;
    *(double *)(ballB + mCGD->Ball_position_off + 8) = *(double *)(ballB + mCGD->Ball_position_off + 8) - impulseY * massRatioB;

    double velMagA = sqrt(*(double *)(ballA + mCGD->Ball_velocity_off + 8) * *(double *)(ballA + mCGD->Ball_velocity_off + 8) + *(double *)(ballA + mCGD->Ball_velocity_off) * *(double *)(ballA + mCGD->Ball_velocity_off));
    double velMagB = sqrt(*(double *)(ballB + mCGD->Ball_velocity_off + 8) * *(double *)(ballB + mCGD->Ball_velocity_off + 8) + *(double *)(ballB + mCGD->Ball_velocity_off) * *(double *)(ballB + mCGD->Ball_velocity_off));
    double velAngleA = atan2(*(double *)(ballA + mCGD->Ball_velocity_off + 8), *(double *)(ballA + mCGD->Ball_velocity_off)) - collisionAngle;
    double velAngleB = atan2(*(double *)(ballB + mCGD->Ball_velocity_off + 8), *(double *)(ballB + mCGD->Ball_velocity_off)) - collisionAngle;  // v26 = v23 - v13, v23 = atan2(velBy, velBx)

    double uA = velMagA * cos(velAngleA);
    double tangA = velMagA * sin(velAngleA);  // v27 = velMagA * sin(velAngleA)
    double uB = velMagB * cos(velAngleB);
    double tangB = velMagB * sin(velAngleB);

    double massB = *(double *)(ballB + mCGD->Ball_mass_off);  // v30
    double massA = *(double *)(ballA + mCGD->Ball_mass_off);  // v32

    double newUA = (uB * (massB + massB) + (massA - massB) * uA) / (massA + massB);  // v33
    double newUB = (uB * (massB - massA) + (massA + massA) * uA) / (massA + massB);  // v34

    double cosCollision = cos(collisionAngle);  // v35/v40
    double perpAngle = collisionAngle + M_PI_2;  // v36
    double sinCollision = sin(collisionAngle);  // v38/v42

    double newVelAX = tangA * cos(perpAngle) + cosCollision * newUA;  // v37
    double newVelAY = tangA * sin(perpAngle) + sinCollision * newUA;  // v39
    double newVelBX = tangB * cos(perpAngle) + cosCollision * newUB;  // v41
    double newVelBY = tangB * sin(perpAngle) + sinCollision * newUB;  // v31 * sinPerp + sin * newUB, but v44 = sin(perpAngle)

    *(double *)(ballA + mCGD->Ball_velocity_off) = newVelAX;
    *(double *)(ballA + mCGD->Ball_velocity_off + 8) = newVelAY;
    *(double *)(ballB + mCGD->Ball_velocity_off) = newVelBX;
    *(double *)(ballB + mCGD->Ball_velocity_off + 8) = newVelBY;
}

void chetoGameFunc::cc_updateVelocitySpin_BallLine(u_long ball, double angle, double edgeRestitutionFactor) {
    //参考 36.4.1 arm64的代码
    double cosAngle = cos(angle);  // v5
    double sinAngle = sin(angle);  // v6
    double negSinAngle = -sinAngle;  // v7
    double velocityX = *(double *)(ball + mCGD->Ball_velocity_off);  // v8
    double velocityY = *(double *)(ball + mCGD->Ball_velocity_off + 8);  // v9
    double spinZ = *(double *)(ball + mCGD->Ball_spin_off + 0x10);  // v11
    double radius = *(double *)(ball + mCGD->Ball_radius_off);  // v10
    u_long settings = *(u_long *)(ball + mCGD->Ball_settings_off);  // v12
    double projNormal = velocityY * negSinAngle + cosAngle * velocityX;  // v13
    double projTangential = cosAngle * velocityY + sinAngle * velocityX;  // v14
    double negProjTangential = -projTangential;  // v15
    double adjustedProjNormal = projNormal - spinZ * radius;  // v16
    double negAdjustedProjNormal = -(projNormal + -spinZ * radius);  // v17
    double frictionFactor = projTangential * -0.54 / radius;  // v18
    if (adjustedProjNormal >= 0.0) {
        negAdjustedProjNormal = projNormal - spinZ * radius;
    }
    double signAdjusted = (adjustedProjNormal <= 0.0) ? -1.0 : 1.0;  // v19
    double negSign = -signAdjusted;  // v20
    double projTangentialAbs = (projTangential < 0.0) ? -projTangential : projTangential;  // v21 = abs(v14) * 0.4, 但先计算abs
    double frictionAmount = projTangentialAbs * 0.4;  // v21 = abs(v14) * 0.4
    double twistAmount = negAdjustedProjNormal / 2.5;  // v22 = abs(v16) / 2.5
    if (twistAmount >= frictionAmount) {
        twistAmount = frictionAmount;  // 修正：min(twistAmount, frictionAmount)
    }
    double adjustValue = twistAmount * negSign;  // v23
    double spinX = *(double *)(ball + mCGD->Ball_spin_off);  // v25
    double spinY = *(double *)(ball + mCGD->Ball_spin_off + 8);  // v24
    double newSpinX = spinY * negSinAngle + cosAngle * spinX;  // v26
    double newSpinY = cosAngle * spinY + sinAngle * spinX;  // v27
    double finalSpinX = newSpinX + frictionFactor;  // v28
    double finalSpinY = projNormal + adjustValue / 2.5;  // v29
    double ballRestitution;  // v31
    if (settings) {
        double tempNewSpinX = newSpinX + frictionFactor;  // v33
        double tempSpinZOld = *(double *)(ball + mCGD->Ball_spin_off + 0x10);  // v34
        ballRestitution = restitution(settings);  // v31 = restitution(baseSoccerBallSettings_v)
        finalSpinX = tempNewSpinX;
        spinZ = tempSpinZOld;
    } else {
        ballRestitution = 0.0;
    }
    double bounciness = ballRestitution * negProjTangential * edgeRestitutionFactor;  // v32
    *(double *)(ball + mCGD->Ball_spin_off) = sinAngle * newSpinY + cosAngle * finalSpinX;  // v6 * v27 + v5 * v28
    *(double *)(ball + mCGD->Ball_spin_off + 8) = cosAngle * newSpinY + negSinAngle * finalSpinX;  // v5 * v27 + v7 * v28
    *(double *)(ball + mCGD->Ball_velocity_off) = sinAngle * bounciness + cosAngle * finalSpinY;  // v6 * v32 + v5 * v29
    *(double *)(ball + mCGD->Ball_velocity_off + 8) = cosAngle * bounciness + negSinAngle * finalSpinY;  // v5 * v32 + v7 * v29
    *(double *)(ball + mCGD->Ball_spin_off + 0x10) = spinZ + adjustValue * -2.5 / radius;  // v11 + v23 * -2.5 / v10
}

void chetoGameFunc::cc_checkGoal_all(u_long table_v) {
    int  shotGoalState = *(int *)(table_v + mCGD->Table__shotGoalState_off);
    if (!shotGoalState) {
        u_long ball_zero = getBallByNumber(table_v, 0);
        int goalState = cc_checkGoal(table_v, ball_zero);
        if (goalState) {
            *(int *)(table_v + mCGD->Table__shotGoalState_off) = goalState;
            RLOGE("[cc_checkGoal_all] ball 0 scored goal: %d", goalState);
            // mGoalCallback 先不管了
        }
    }
}

/*
 * 1.只计算小球，大球就算进了球门，也是0
 * 2.返回1，表示进了左边球门，返回2表示进了右边球门，返回0表示没有进球，
 * 3.lucky shot也是一样，它只有右边门，进球返回2，进的是右边球门，
 * 结论，如果要判断，只有返回2的情况才是我方进了正确球门，
 * */
int chetoGameFunc::cc_checkGoal(u_long table_v, u_long ball_v) {
    //参考 36.4.1 arm64的代码
    u_long soccerTableSettings_v = soccerTableSettings();  // v4
    double halfScoreHeight = 0.0;  // v7
    if (isValidPtr(soccerTableSettings_v)) {
        halfScoreHeight = scoreHeight() * 0.5;
    }

    double ballY = *(double *)(ball_v + mCGD->Ball_position_off + 8);  // v8 = ball y (0x10)
    if (ballY <= -halfScoreHeight || ballY >= halfScoreHeight) {
        return 0;
    }

    double ballRadius = *(double *)(ball_v + mCGD->Ball_radius_off);  // ball radius (0x40)
    double effectiveRadius = (ballRadius <= 3.9000001) ? ballRadius : 0.0;  // v13， 小球半径是 3.900000

    double ballXPlusRadius = *(double *)(ball_v + mCGD->Ball_position_off) + effectiveRadius;  // v14 = ball x + effectiveRadius (0x08)
    double scoreLineValue = scoreLine();  // v11

    if (ballXPlusRadius >= -scoreLineValue) {
        double ballXMinusRadius = *(double *)(ball_v + mCGD->Ball_position_off) - effectiveRadius;  // v18 = ball x - effectiveRadius
        if (ballXMinusRadius <= scoreLineValue) {
            return 0;
        }
        if (*(bool *)(table_v + mCGD->Table_mFlipped_off)) {  // v20 > scoreLine, check flipped (0x44A)
            return 1;
        } else {
            return 2;
        }
    } else {
        if (*(bool *)(table_v + mCGD->Table_mFlipped_off)) {
            return 2;
        } else {
            return 1;
        }
    }
}

void chetoGameFunc::cc_handleCollision(u_long table_v, u_long collision_v) {
    double collisionTime = 0.0;  // v6
    if (collision_v) {
        collisionTime = cc_time(collision_v);
    }

    double currentTime = collisionTime +  (double)(cc_get_monotonic_time_ns() / 1000000ULL);
    cc_setTime(collision_v, currentTime);

    u_long type_BallBallCollision = getGlobalClass((char*)"BallBallCollision");

#if defined(__LP64__)
    u_long of_isKindOfClass = 0x259AF08;
    u_long of_collisions = 0x259A968;
    u_long of_addObject = 0x259ADA8;
#else
    u_long of_isKindOfClass = 0x18B59D4;
    u_long of_collisions = 0x18B5704;
    u_long of_addObject = 0x18B5924;
#endif


    u_long (*isKindOfClass_fun)(u_long obj, char **a2, u_long type_clz);
    *(u_long *) (&isKindOfClass_fun) = getClassFunc(collision_v, mCGD->sobase + of_isKindOfClass); // of_isKindOfClass
    RLOGE("[cc_handleCollision] isKindOfClass_fun:%p", (u_long)isKindOfClass_fun - mCGD->sobase);

    u_long ballBallClsId = type_BallBallCollision;
    if (isKindOfClass_fun(collision_v, nullptr, ballBallClsId)) {
        // BallBallCollision 结构体
        u_long ballA_v = *(u_long *)(collision_v + mCGD->BallBallCollision_mBallA_off);
        u_long ballB_v =  *(u_long *)(collision_v + mCGD->BallBallCollision_mBallB_off);
        cc_updateVelocity_ballA_ballB(ballA_v, ballB_v);

        // 发送mBallBallCollisionEvent
        u_long collisionEvent_v = *(u_long *)(table_v +mCGD->Table_mBallBallCollisionEvent_off);  // 0x420
        u_long (*collisions_fun)(u_long obj, char **a2);
        *(u_long *) (&collisions_fun) = getClassFunc(collisionEvent_v, mCGD->sobase + of_collisions); // of_collisions
        RLOGE("[cc_handleCollision] mBallBallCollisionEvent collisions_fun:%p", (u_long)collisions_fun - mCGD->sobase);
        u_long collisionsArray_v = collisions_fun(collisionEvent_v, nullptr);

        u_long (*addObject_fun)(u_long obj, char **a2, u_long obj2);
        *(u_long *) (&addObject_fun) = getClassFunc(collisionsArray_v, mCGD->sobase + of_addObject); // of_addObject_
        RLOGE("[cc_handleCollision] mBallBallCollisionEvent addObject_fun:%p", (u_long)addObject_fun - mCGD->sobase);
        addObject_fun(collisionsArray_v, nullptr, collision_v);
        return;
    }

    u_long type_BallLineCollision = getGlobalClass((char*)"BallLineCollision");
    u_long ballLineClsId = type_BallLineCollision;
    if (isKindOfClass_fun(collision_v, nullptr, ballLineClsId)) {
        // BallLineCollision 结构体
        u_long ball_v = *(u_long *)(collision_v + mCGD->BallCollision_mBall_off);
        double lineAngle = 0.0;  // lineAngle
        if (collision_v) {
            lineAngle = *(double *)(collision_v + mCGD->BallLineCollision_mAngle_off);
        }
        double edgeRestitution = 0.0;  // v23
        u_long tableSettings_v = *(u_long *)(table_v + mCGD->Table_mTableSettings_off);
        if (tableSettings_v) {
            edgeRestitution = *(double *)(tableSettings_v + mCGD->SoccerTableSettings_mEdgeRestitutionFactor_off);
        }
        cc_updateVelocitySpin_BallLine(ball_v, lineAngle, edgeRestitution);

        double velMag = sqrt(*(double *)(ball_v + mCGD->Ball_velocity_off + 8) * *(double *)(ball_v + mCGD->Ball_velocity_off + 8) + *(double *)(ball_v + mCGD->Ball_velocity_off) * *(double *)(ball_v + mCGD->Ball_velocity_off));
        if (velMag > 500.0) {
            double velX = *(double *)(ball_v + mCGD->Ball_velocity_off);
            double velY = *(double *)(ball_v + mCGD->Ball_velocity_off + 8);
            double invMag = 1.0 / velMag;
            *(double *)(ball_v + mCGD->Ball_velocity_off) = velX * invMag * 150.0;
            *(double *)(ball_v + mCGD->Ball_velocity_off + 8) = velY * invMag * 150.0;
        }

        if (*(int *)(ball_v + mCGD->Ball_number_off) == 0) { // 只处理小球，编号为0
            int goalState = cc_checkGoal(table_v, ball_v);
            if (goalState != 0) {
                double velMagAfter = sqrt(*(double *)(ball_v + mCGD->Ball_velocity_off + 8) * *(double *)(ball_v + mCGD->Ball_velocity_off + 8) + *(double *)(ball_v + mCGD->Ball_velocity_off) * *(double *)(ball_v + mCGD->Ball_velocity_off));
                double capSpeed = 50.0;
                if (isOnGoldenShotGame()) {
                    capSpeed = 45.0;
                }
                if (velMagAfter > capSpeed) {
                    double velX = *(double *)(ball_v + mCGD->Ball_velocity_off);
                    double velY = *(double *)(ball_v + mCGD->Ball_velocity_off + 8);
                    double invMagAfter = 1.0 / velMagAfter;
                    *(double *)(ball_v + mCGD->Ball_velocity_off) = velX * invMagAfter * capSpeed;
                    *(double *)(ball_v + mCGD->Ball_velocity_off + 8) = velY * invMagAfter * capSpeed;
                }
                *(double *)(ball_v + mCGD->Ball_spin_off) *= 0.25;
                *(double *)(ball_v + mCGD->Ball_spin_off + 8) *= 0.25;
                *(double *)(ball_v + mCGD->Ball_spin_off + 0x10) *= 0.25;
            }
        }

        // 发送mBallCushionCollisionEvent
        u_long collisionEvent_v = *(u_long *)(table_v + mCGD->Table_mBallCushionCollisionEvent_off);  // 0x428
        u_long (*collisions_fun)(u_long obj, char **a2);
        *(u_long *) (&collisions_fun) = getClassFunc(collisionEvent_v, mCGD->sobase + of_collisions); // of_collisions
        RLOGE("[cc_handleCollision] mBallCushionCollisionEvent collisions_fun:%p", (u_long)collisions_fun - mCGD->sobase);
        u_long collisionsArray_v = collisions_fun(collisionEvent_v, nullptr);

        u_long (*addObject_fun)(u_long obj, char **a2, u_long obj2);
        *(u_long *) (&addObject_fun) = getClassFunc(collisionsArray_v, mCGD->sobase + of_addObject); // of_addObject_
        RLOGE("[cc_handleCollision] mBallCushionCollisionEvent addObject_fun:%p", (u_long)addObject_fun - mCGD->sobase);
        addObject_fun(collisionsArray_v, nullptr, collision_v);
        return;
    }

    u_long type_BallPointCollision = getGlobalClass((char*)"BallPointCollision");
    u_long ballPointClsId = type_BallPointCollision;
    if (isKindOfClass_fun(collision_v, nullptr, ballPointClsId)) {
        // BallPointCollision 结构体
        u_long ball_v = *(u_long *)(collision_v + mCGD->BallCollision_mBall_off);
        double pointX = 0.0;  // v50
        double pointY = 0.0;  // v51
        if (collision_v) {
            pointX = *(double *)(collision_v + mCGD->BallPointCollision_mPoint_off);
            pointY = *(double *)(collision_v + mCGD->BallPointCollision_mPoint_off + 8);
        }
        double angle = -safe_atan(pointY - *(double *)(ball_v + mCGD->Ball_position_off + 8), -(pointX - *(double *)(ball_v + mCGD->Ball_position_off)));
        double edgeRestitution = 0.0;  // v50
        u_long tableSettings_v = *(u_long *)(table_v + mCGD->Table_mTableSettings_off);
        if (tableSettings_v) {
            edgeRestitution = *(double *)(tableSettings_v + mCGD->SoccerTableSettings_mEdgeRestitutionFactor_off);
        }
        cc_updateVelocitySpin_BallLine(ball_v, angle, edgeRestitution);

        // 发送mBallCushionCollisionEvent
        u_long collisionEvent_v = *(u_long *)(table_v + mCGD->Table_mBallCushionCollisionEvent_off);  // 0x428
        u_long (*collisions_fun)(u_long obj, char **a2);
        *(u_long *) (&collisions_fun) = getClassFunc(collisionEvent_v, mCGD->sobase + of_collisions); // of_collisions
        RLOGE("[cc_handleCollision] mBallCushionCollisionEvent collisions_fun:%p", (u_long)collisions_fun - mCGD->sobase);
        u_long collisionsArray_v = collisions_fun(collisionEvent_v, nullptr);

        u_long (*addObject_fun)(u_long obj, char **a2, u_long obj2);
        *(u_long *) (&addObject_fun) = getClassFunc(collisionsArray_v, mCGD->sobase + of_addObject); // of_addObject_
        RLOGE("[cc_handleCollision] mBallCushionCollisionEvent addObject_fun:%p", (u_long)addObject_fun - mCGD->sobase);
        addObject_fun(collisionsArray_v, nullptr, collision_v);
        return;
    }
}

void chetoGameFunc::cc_handleCollision_easy(u_long table_v, u_long collision_v) {
    double collisionTime = 0.0;  // v6
    if (collision_v) {
        collisionTime = cc_time(collision_v);
    }

    // 不需要时间戳也不影响
//    double currentTime = collisionTime +  (double)(cc_get_monotonic_time_ns() / 1000000ULL);
//    cc_setTime(collision_v, currentTime);

    u_long type_BallBallCollision = getGlobalClass((char*)"BallBallCollision");
    u_long type_BallLineCollision = getGlobalClass((char*)"BallLineCollision");
    u_long type_BallPointCollision = getGlobalClass((char*)"BallPointCollision");

    if (cc_isKindOfClass(collision_v, type_BallBallCollision)) {
        // BallBallCollision 结构体
        u_long ballA_v = *(u_long *)(collision_v + mCGD->BallBallCollision_mBallA_off);
        u_long ballB_v =  *(u_long *)(collision_v + mCGD->BallBallCollision_mBallB_off);
//        chetoBkBallPtr chetoBallA_v = new chetoBkBall(mCalc, ballA_v);
//        chetoBkBallPtr chetoBallB_v = new chetoBkBall(mCalc, ballB_v);
//        updateVelocity_ballA_ballB_my(chetoBallA_v, chetoBallB_v);
        cc_updateVelocity_ballA_ballB(ballA_v, ballB_v);
//        RLOGE("%s", mCalc->mDebug->printCmpOsBall_s("cc_handleCollision_easy BallA", ballA_v, chetoBallA_v).c_str());
//        RLOGE("%s", mCalc->mDebug->printCmpOsBall_s("cc_handleCollision_easy BallB", ballB_v, chetoBallB_v).c_str());
//        delete chetoBallA_v;
//        delete chetoBallB_v;

//        // 发送mBallBallCollisionEvent, 屏蔽只是没有碰撞声音
//        u_long collisionEvent_v = *(u_long *)(table_v +mCGD->Table_mBallBallCollisionEvent_off);  // 0x420
//        u_long (*collisions_fun)(u_long obj, char **a2);
//        *(u_long *) (&collisions_fun) = getClassFunc(collisionEvent_v, mCGD->sobase + 0x18B5704); // of_collisions
//        RLOGE("[cc_handleCollision] mBallBallCollisionEvent collisions_fun:%p", (u_long)collisions_fun - mCGD->sobase);
//        u_long collisionsArray_v = collisions_fun(collisionEvent_v, nullptr);
//
//        u_long (*addObject_fun)(u_long obj, char **a2, u_long obj2);
//        *(u_long *) (&addObject_fun) = getClassFunc(collisionsArray_v, mCGD->sobase + 0x18B5924); // of_addObject_
//        RLOGE("[cc_handleCollision] mBallBallCollisionEvent addObject_fun:%p", (u_long)addObject_fun - mCGD->sobase);
//        addObject_fun(collisionsArray_v, nullptr, collision_v);
        return;
    }

    if (cc_isKindOfClass(collision_v, type_BallLineCollision)) {
        // BallLineCollision 结构体
        u_long ball_v = *(u_long *)(collision_v + mCGD->BallCollision_mBall_off);
        double lineAngle = 0.0;  // lineAngle
        if (collision_v) {
            lineAngle = *(double *)(collision_v + mCGD->BallLineCollision_mAngle_off);
        }
        double edgeRestitution = 0.0;  // v23
        u_long tableSettings_v = *(u_long *)(table_v + mCGD->Table_mTableSettings_off);
        if (tableSettings_v) {
            edgeRestitution = *(double *)(tableSettings_v + mCGD->SoccerTableSettings_mEdgeRestitutionFactor_off);
        }

//        chetoBkBallPtr chetoBall_v = new chetoBkBall(mCalc, ball_v);
//        updateVelocitySpin_BallLine_my(chetoBall_v, lineAngle, edgeRestitution);
        cc_updateVelocitySpin_BallLine(ball_v, lineAngle, edgeRestitution);
//        RLOGE("%s", mCalc->mDebug->printCmpOsBall_s("cc_handleCollision_easy BallLine", ball_v, chetoBall_v).c_str());
//        delete chetoBall_v;

        double velMag = sqrt(*(double *)(ball_v + mCGD->Ball_velocity_off + 8) * *(double *)(ball_v + mCGD->Ball_velocity_off + 8) + *(double *)(ball_v + mCGD->Ball_velocity_off) * *(double *)(ball_v + mCGD->Ball_velocity_off));
        if (velMag > 500.0) {
            double velX = *(double *)(ball_v + mCGD->Ball_velocity_off);
            double velY = *(double *)(ball_v + mCGD->Ball_velocity_off + 8);
            double invMag = 1.0 / velMag;
            *(double *)(ball_v + mCGD->Ball_velocity_off) = velX * invMag * 150.0;
            *(double *)(ball_v + mCGD->Ball_velocity_off + 8) = velY * invMag * 150.0;
        }

        if (*(int *)(ball_v + mCGD->Ball_number_off) == 0) { // 只处理小球，编号为0
            int goalState = cc_checkGoal(table_v, ball_v);
            if (goalState != 0) {
                double velMagAfter = sqrt(*(double *)(ball_v + mCGD->Ball_velocity_off + 8) * *(double *)(ball_v + mCGD->Ball_velocity_off + 8) + *(double *)(ball_v + mCGD->Ball_velocity_off) * *(double *)(ball_v + mCGD->Ball_velocity_off));
                double capSpeed = 50.0;
                if (isOnGoldenShotGame()) {
                    capSpeed = 45.0;
                }
                if (velMagAfter > capSpeed) {
                    double velX = *(double *)(ball_v + mCGD->Ball_velocity_off);
                    double velY = *(double *)(ball_v + mCGD->Ball_velocity_off + 8);
                    double invMagAfter = 1.0 / velMagAfter;
                    *(double *)(ball_v + mCGD->Ball_velocity_off) = velX * invMagAfter * capSpeed;
                    *(double *)(ball_v + mCGD->Ball_velocity_off + 8) = velY * invMagAfter * capSpeed;
                }
                *(double *)(ball_v + mCGD->Ball_spin_off) *= 0.25;
                *(double *)(ball_v + mCGD->Ball_spin_off + 8) *= 0.25;
                *(double *)(ball_v + mCGD->Ball_spin_off + 0x10) *= 0.25;
            }
        }

//        // 发送mBallCushionCollisionEvent
//        u_long collisionEvent_v = *(u_long *)(table_v + mCGD->Table_mBallCushionCollisionEvent_off);  // 0x428
//        u_long (*collisions_fun)(u_long obj, char **a2);
//        *(u_long *) (&collisions_fun) = getClassFunc(collisionEvent_v, mCGD->sobase + 0x18B5704); // of_collisions
//        RLOGE("[cc_handleCollision] mBallCushionCollisionEvent collisions_fun:%p", (u_long)collisions_fun - mCGD->sobase);
//        u_long collisionsArray_v = collisions_fun(collisionEvent_v, nullptr);
//
//        u_long (*addObject_fun)(u_long obj, char **a2, u_long obj2);
//        *(u_long *) (&addObject_fun) = getClassFunc(collisionsArray_v, mCGD->sobase + 0x18B5924); // of_addObject_
//        RLOGE("[cc_handleCollision] mBallCushionCollisionEvent addObject_fun:%p", (u_long)addObject_fun - mCGD->sobase);
//        addObject_fun(collisionsArray_v, nullptr, collision_v);
        return;
    }


    if (cc_isKindOfClass(collision_v, type_BallPointCollision)) {
        // BallPointCollision 结构体
        u_long ball_v = *(u_long *)(collision_v + mCGD->BallCollision_mBall_off);
        double pointX = 0.0;  // v50
        double pointY = 0.0;  // v51
        if (collision_v) {
            pointX = *(double *)(collision_v + mCGD->BallPointCollision_mPoint_off);
            pointY = *(double *)(collision_v + mCGD->BallPointCollision_mPoint_off + 8);
        }
        double angle = -safe_atan(pointY - *(double *)(ball_v + mCGD->Ball_position_off + 8), -(pointX - *(double *)(ball_v + mCGD->Ball_position_off)));
        double edgeRestitution = 0.0;  // v50
        u_long tableSettings_v = *(u_long *)(table_v + mCGD->Table_mTableSettings_off);
        if (tableSettings_v) {
            edgeRestitution = *(double *)(tableSettings_v + mCGD->SoccerTableSettings_mEdgeRestitutionFactor_off);
        }

//        chetoBkBallPtr chetoBall_v = new chetoBkBall(mCalc, ball_v);
//        updateVelocitySpin_BallLine_my(chetoBall_v, angle, edgeRestitution);
        cc_updateVelocitySpin_BallLine(ball_v, angle, edgeRestitution);
//        RLOGE("%s", mCalc->mDebug->printCmpOsBall_s("cc_handleCollision_easy BallPoint", ball_v, chetoBall_v).c_str());
//        delete chetoBall_v;

//        // 发送mBallCushionCollisionEvent
//        u_long collisionEvent_v = *(u_long *)(table_v + mCGD->Table_mBallCushionCollisionEvent_off);  // 0x428
//        u_long (*collisions_fun)(u_long obj, char **a2);
//        *(u_long *) (&collisions_fun) = getClassFunc(collisionEvent_v, mCGD->sobase + 0x18B5704); // of_collisions
//        RLOGE("[cc_handleCollision] mBallCushionCollisionEvent collisions_fun:%p", (u_long)collisions_fun - mCGD->sobase);
//        u_long collisionsArray_v = collisions_fun(collisionEvent_v, nullptr);
//
//        u_long (*addObject_fun)(u_long obj, char **a2, u_long obj2);
//        *(u_long *) (&addObject_fun) = getClassFunc(collisionsArray_v, mCGD->sobase + 0x18B5924); // of_addObject_
//        RLOGE("[cc_handleCollision] mBallCushionCollisionEvent addObject_fun:%p", (u_long)addObject_fun - mCGD->sobase);
//        addObject_fun(collisionsArray_v, nullptr, collision_v);
        return;
    }
}

void chetoGameFunc::cc_handleRotate(u_long ball_v, double oneLoopTime, double frictionFactor) {
    if (cc_isMovingOrSpinning(ball_v)) {
        double velocityY = *(double *)(ball_v + mCGD->Ball_velocity_off + 8);  // v7 = velocity y (0x20)
        double spinX = *(double *)(ball_v + mCGD->Ball_spin_off);  // v8 = spin x (0x28)
        double radius = *(double *)(ball_v + mCGD->Ball_radius_off);  // v9 = radius (0x40)
        double spinY = *(double *)(ball_v + mCGD->Ball_spin_off + 8);  // v10 = spin y (0x30)
        double velocityX = *(double *)(ball_v + mCGD->Ball_velocity_off);  // v11 = velocity x (0x18)
        double spinZ = *(double *)(ball_v + mCGD->Ball_spin_off + 0x10);  // v30 = spin z (0x38)

        double deltaTangential = -(velocityY - spinX * radius);  // v12 = -(vy - spinX * r)
        double deltaNormal = -(velocityX + spinY * radius);  // v13 = -(vx + spinY * r)
        double deltaMag = sqrt(deltaTangential * deltaTangential + deltaNormal * deltaNormal);  // v14
        double scaledMag = deltaMag * 0.00145772595;  // v15 = deltaMag * 0.00145772595

        if (scaledMag > 1.0e-11) {
            double applyTime = (scaledMag >= oneLoopTime) ? oneLoopTime : scaledMag;  // v16 = min(scaledMag, oneLoopTime)
            double adjustFactor = applyTime * 196.0 / deltaMag;  // v17 = applyTime * 196.0 / deltaMag
            double adjustTangential = deltaTangential * adjustFactor;  // v18 = deltaTangential * adjustFactor
            double adjustNormal = deltaNormal * adjustFactor;  // v19 = deltaNormal * adjustFactor
            velocityX += adjustNormal;  // vx += adjustNormal
            velocityY += adjustTangential;  // vy += adjustTangential
            spinX -= adjustTangential * 2.5 / radius;  // spinX -= adjustTangential * 2.5 / r
            spinY += adjustNormal * 2.5 / radius;  // spinY += adjustNormal * 2.5 / r
        }

        if (scaledMag < oneLoopTime) {
            double remainingTime = oneLoopTime - scaledMag;  // v20 = oneLoopTime - scaledMag
            double ballFriction = 0.0;  // v21
            u_long ballSettings_v = *(u_long *)(ball_v + mCGD->Ball_settings_off);  // 0x68
            if (ballSettings_v) {
                ballFriction = friction(ballSettings_v);
            }
            double deceleration = remainingTime * (ballFriction * frictionFactor * -980.0) / sqrt(velocityY * velocityY + velocityX * velocityX);  // v24
            double frictionScale = fmax(deceleration + 1.0, 0.0);  // v24 = max(deceleration + 1.0, 0.0)
            velocityY *= frictionScale;  // vy *= frictionScale
            double negVelocityX = -(velocityX * frictionScale);  // v25 = -(vx * frictionScale)
            velocityX *= frictionScale;  // vx *= frictionScale
            spinX = velocityY / radius;  // spinX = vy / r
            spinY = negVelocityX / radius;  // spinY = negVx / r
        }

        *(double *)(ball_v + mCGD->Ball_velocity_off) = velocityX;
        *(double *)(ball_v + mCGD->Ball_velocity_off + 8) = velocityY;
        *(double *)(ball_v + mCGD->Ball_spin_off) = spinX;
        *(double *)(ball_v + mCGD->Ball_spin_off + 8) = spinY;

        double spinZDelta = oneLoopTime * 9.8;  // v26 = oneLoopTime * 9.8
        if (*(int *)(ball_v + mCGD->Ball_number_off)) {  // if number != 0
            spinZDelta = oneLoopTime * 9.8 * 0.5;  // v26 *= 0.5
        }
        double spinZMin = fmin(spinZ + spinZDelta, 0.0);  // v27 = min(spinZ + delta, 0.0)
        double spinZMax = fmax(spinZ - spinZDelta, 0.0);  // v28 = max(spinZ - delta, 0.0)
        double newSpinZ = (spinZ <= 0.0) ? spinZMin : spinZMax;  // v28 = (spinZ <= 0) ? min : max
        *(double *)(ball_v + mCGD->Ball_spin_off + 0x10) = newSpinZ;
    }
}

bool chetoGameFunc::cc_rotateBalls_visualRequired(u_long table_v, double oneLoopTime, bool isSpin) {
    // 这里游戏可能使用了临时table，所以不能使用 balls();
    safe_read(u_long, balls_v, table_v, mCGD->Table_mBalls_off);
    u_long v20[16] = {0};
    u_long count = countByEnumeratingWithState(balls_v, v20);
    if (count == 0) {
        return false;
    }

    bool ret = false;  // ret
    do {
        for (int i = 0; i < count; ++i) {
            safe_read(u_long, ball_v, v20[1], sizeof(u_long) * i);
            if (onTable(ball_v)) {
                if (isSpin
                    && (*(double *)(ball_v + mCGD->Ball_spin_off) != 0.0 || *(double *)(ball_v + mCGD->Ball_spin_off + 8) != 0.0 || *(double *)(ball_v + mCGD->Ball_spin_off + 0x10) != 0.0)) {
                    // applyVisualRotation 是一个旋转的视觉特效，不加就没特效而已
                    ret = true;
                }
                double friction = frictionFactor();  // from tableSettings
                cc_handleRotate(ball_v, oneLoopTime, friction);
            }
        }
        count = countByEnumeratingWithState(balls_v, v20);
    } while (count);
    return ret;
}

bool chetoGameFunc::cc_process_visualsRequired(u_long table_v, double oneLoopTime, bool isSpin) {
    bool isMove = false;  // isMove
    double remainTime = oneLoopTime;  // remainTime
    if (oneLoopTime <= 1.0e-11) {
        return false;
    }

    do {
        u_long collision_v = cc_findFirstCollision(remainTime);  // collision_cur

//        // 下面 自实现的测试代码-----------------------------------------------
//        bool isMove_my = false;  // isMove
//        chetoCalcBackUp* BK = mCalc->mBK;
//        BK->copyBalls(mCalc); // 先同步一次balls
//        chetoCollisionPtr chetoCollisionPtr = findFirstCollision_my(BK,  table_v,  remainTime);
//        // 比较自实现和系统实现的结果
//        if (chetoCollisionPtr && collision_v) {
//            // 都有碰撞，比较是否相同
//            bool isSame = chetoCollisionPtr->cmpSysCollision(collision_v, mCalc);
//            if (isSame) {
//                RLOGE("[cc_process] Collision comparison: SAME");
//            } else {
//                RLOGE("[cc_process] Collision comparison: DIFFERENT");
//            }
//        }
//        // 模拟自实现的球移动和碰撞处理逻辑
//        double moveTime_my = remainTime;  // moveTime
//        if (chetoCollisionPtr) {
//            moveTime_my = chetoCollisionPtr->mTime;
//        }
//
//        for (int i = 0; i < BK->mCopyCount; ++i) {
//            chetoBkBallPtr ball_my = BK->objectAtIndex(i);
//            if (ball_my && ball_my->mState == 1) { // 只处理在桌上的球
//                bool isRotating_my;
//                if (isSpin) {
//                    isRotating_my = ball_my->isMovingOrSpinning();
//                } else {
//                    isRotating_my = ball_my->isMoving();
//                }
//                if (isRotating_my) {
//                    ball_my->move(moveTime_my);  // 自实现移动
//                    isMove_my = true;
//                } else {
//                    ball_my->stop();  // 自实现停止
//                }
//            }
//        }
//
//        // 使用自实现的碰撞处理
//        if (chetoCollisionPtr) {
//            handleCollision_easy_my(table_v, chetoCollisionPtr);
//        }

        double moveTime = remainTime;  // moveTime
        if (collision_v) {
            moveTime = cc_time(collision_v);
        }

        safe_read(u_long, balls_v, table_v, mCGD->Table_mBalls_off);
        u_long v20[16] = {0};  // var70
        u_long count = countByEnumeratingWithState(balls_v, v20);  // count
        if (count != 0) {
            do {
                for (u_long i = 0; i < count; ++i) {
                    safe_read(u_long, ball_v, v20[1], sizeof(u_long) * i);

                    int ballState = *(int *)(ball_v + mCGD->Ball_state_off);  // v20 = 0x5C
                    bool isRotating;
                    if (isSpin) {
                        isRotating = cc_isMovingOrSpinning(ball_v);
                    } else {
                        isRotating = cc_isMoving(ball_v);
                    }
                    if (isRotating && ballState == 1) {
                        cc_move(ball_v, moveTime);  // of_move_
                        isMove = true;
                    } else {
                        cc_stop(ball_v);  // of_stop
                    }
                }
                count = countByEnumeratingWithState(balls_v, v20);
            } while (count);
        }

        if (collision_v) {
            cc_handleCollision_easy(table_v, collision_v);
        }

//         // 下面 自实现的测试代码-----------------------------------------------
//        mCalc->mDebug->printCmpOsTable("cc_process after handleCollision", table_v, mCalc->mBK);
//        if (chetoCollisionPtr) {
//            delete chetoCollisionPtr;
//            chetoCollisionPtr = nullptr;
//        }
#if defined(__LP64__)
        u_long of_checkGoal = 0x259A928;
#else
        u_long of_checkGoal = 0x18B56E4;
#endif


       //cc_checkGoal_all(table_v);
        void (*checkGoal_fun)(u_long table, char** a2);
        *(u_long *) (&checkGoal_fun) = getClassFunc(table_v, mCGD->sobase + of_checkGoal); // of_checkGoal
        checkGoal_fun(table_v, nullptr);

        remainTime = remainTime - moveTime;
    } while (remainTime > 1.0e-11);

//    chetoCalcBackUp* BK = mCalc->mBK;
//    BK->copyBalls(mCalc, table_v); // 先同步一次balls
    bool hasVisual = cc_rotateBalls_visualRequired(table_v, oneLoopTime, isSpin);
//    bool hasVisual_my = rotateBalls_visualRequired_my(BK, table_v, oneLoopTime, isSpin); // 使用自实现的旋转
//    if (hasVisual != hasVisual_my) {
//        RLOGE("[cc_process] Rotate comparison not same: SYSTEM=%d, MY=%d", hasVisual, hasVisual_my);
//    }
//    mCalc->mDebug->printCmpOsTable("cc_process after rotateBalls",  table_v, mCalc->mBK);
    return (hasVisual || isMove);
}