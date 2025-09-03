#include "chetoGameData.h"
#include "sk_jni.h"
#include "chetoCalc.h"

chetoGameData::chetoGameData() {

}

chetoGameData::~chetoGameData() {

}

void chetoGameData::initRemoteData(u_long so_base, std::string so_name) {
    if (mIsInit) {
        return;
    }
    sobase = so_base;
    soname = so_name;
    RLOGE("initRemoteData sobase: 0x%lx, soname:%s", sobase, soname.c_str());

    mainManager_add_off = 0x1A4A75C; // sharedMainManager
    gameManager_add_off = 0x1A40718; // sharedGameplayManager
    menuManager_add_off = 0x1A55708; // sharedMenuManager
    adsManager_add_off = 0x1A80F64;  // sharedAdsManager
    userInfo_add_off = 0x1A7DE20;    // sharedUserInfo

    getGlobalClass_fun_off = 0x11ACF14;
    getClassFunc_fun_off = 0x11AE738;

    // MainManager
    /*
.data:0177218C 91 96 70 00                                   DCD aMstatemanager      ; "mStateManager"
.data:01772190 7E 67 73 00                                   DCD aStatemanager       ; "@\"StateManager\""
.data:01772194 84 02 00 00                                   DCD stru_280.st_value
 * */
    MainManager_mStateManager_off = 0x284; // 注意，它和 8 ball不同，8 ball是从gameManager中获得，它是从mainManager中获得

    // GameplayManager
    /*
.data:0172CBC0 D5 08 6F 00                                   DCD aTable_0            ; "_table"
.data:0172CBC4 D1 51 73 00                                   DCD aTable_1            ; "@\"Table\""
.data:0172CBC8 C4 02 00 00                                   DCD 0x2C4
     * */
    GameplayManager__gameplayController_off = 0x2B0;
    GameplayManager__table_off = 0x2C4;
    GameplayManager_mSoccerControls_off = 0x2C8;
    GameplayManager__gameMode_off = 0x2D0;


    // UserInfo
    /*
.data:018D4668 99 23 6B 00                                   DCD aMispayingcusto     ; "mIsPayingCustomer"
.data:018D466C 1A C2 78 00                                   DCD aC_1                ; "c"
.data:018D4670 08 01 00 00                                   DCD dword_108
     * */
    UserInfo_mIsPayingCustomer_off = 0x108; // mIsPayingCustomer, 相对于36.3.4改变了

    // SoccerControls
    /*
.data:01876420 46 5B 78 00                                   DCD aVirtualpowerce     ; "virtualPowerCenter"
.data:01876424 A0 FA 7D 00                                   DCD aXDYD               ; "{?=\"x\"d\"y\"d}"
.data:01876428 90 02 00 00                                   DCD 0x290
     * */
    SoccerControls_virtualPowerCenter_off = 0x290;
    SoccerControls_virtualPowerPoint_off = 0x2B0;

    // Table
    /*
.data:018B53A0 18 D9 7C 00                                   DCD aMteam1             ; "mTeam1"
.data:018B53A4 2C 5C 7A 00                                   DCD aNsobjectTeamse     ; "@\"NSObject<TeamSettingsProtocol>\""
.data:018B53A8 88 02 00 00                                   DCD 0x288
     * */
    Table_mTableSettings_off = 0x284;
    Table_mTeam1_off = 0x288;
    Table_mTeam2_off = 0x28C;
    Table_mPlaygroundNode_off = 0x294;
    Table_mBalls_off = 0x2A4; // getBalls
    Table_mSelectedBall_off = 0x2A8;
    Table_mTableShape_off = 0x2AC; // mTableShape
    Table_mBallBallCollisionEvent_off = 0x2B8;
    Table_mBallCushionCollisionEvent_off = 0x2BC;
    Table_mWasSomethingMoving_off = 0x2C1;
    Table_mFlipped_off = 0x2D6; // 这个是bool类型的，表示是否翻转了
    Table__shotGoalState_off = 0x31C;
    Table__minPower_off = 0x320;
    Table__maxPower_off = 0x328;

    // SoccerTeamSettings
    /*
.data:0188E848 65 3A 69 00                                   DCD aMproperties        ; "mProperties"
.data:0188E84C CD 0D 70 00                                   DCD aTeamproperties_1   ; "@\"TeamProperties\""
.data:0188E850 20 00 00 00                                   DCD 0x20
     * */
    SoccerTeamSettings_mProperties_off = 0x20;

    // TeamProperties
    /*
.data:0188EE30 EC 8A 7D 00                                   DCD aValues             ; "values"
.data:0188EE34 66 7C 80 00                                   DCD a3d                 ; "[3d]"
.data:0188EE38 08 00 00 00                                   DCD 8
     * */
    TeamProperties_values_off = 0x8;
    TeamProperties_levels_off = 0x20;

    // Ball
    /*
.data:016D95A8 E6 8C 72 00                                   DCD aPosition           ; "position"
.data:016D95AC A0 FA 7D 00                                   DCD aXDYD               ; "{?=\"x\"d\"y\"d}"
.data:016D95B0 08 00 00 00                                   DCD 8
     */
    Ball_position_off = 0x08;
    Ball_velocity_off = 0x18;
    Ball_spin_off = 0x28;
    Ball_radius_off = 0x40;
    Ball_mass_off = 0x50;// 球的质量
    Ball_number_off = 0x58;
    Ball_state_off = 0x5c;
    Ball_modified_off = 0x60;
    Ball_movable_off = 0x61;
    Ball_settings_off = 0x64;
    Ball_team_off = 0x70; //TeamSettingsProtocol结构体，它的第一个参数是 teamId

    // CCNode
    /*
.data:019B0098 49 CB 6C 00                                   DCD aTransform_1        ; "_transform"
.data:019B009C 3A C5 7B 00                                   DCD aAFBFCFDFTxFTyF     ; "{?=\"a\"f\"b\"f\"c\"f\"d\"f\"tx\"f\"ty"...
.data:019B00A0 A8 01 00 00                                   DCD 0x1A8
     * */
    CCNode__transform_off = 0x1a8;
    CCNode__position_off = 0x1d8;
    CCNode__parent_off = 0x1fc;
    CCNode__isTransformDirty_off = 0x24c;

    // Collision
    /*
data:016F3C2C EF 0E 78 00                                   DCD aMtime              ; "mTime"
.data:016F3C30 78 5E 7C 00                                   DCD aD_8                ; "d"
.data:016F3C34 08 00 00 00                                   DCD 8
     * */
    Collision_mTime_off = 0x8;
    Collision_mForce_off = 0x10;

    //BallCollision
    /*
.data:016F3EC4 7C 98 75 00                                   DCD aMball              ; "mBall"
.data:016F3EC8 CD 08 6F 00                                   DCD aBall               ; "@\"Ball\""
.data:016F3ECC 18 00 00 00                                   DCD 0x18
     * */
    BallCollision_mBall_off = 0x18;

    // BallBallCollision
    /*
 .data:016F3DA4 C2 51 6E 00                                   DCD aMballa             ; "mBallA"
.data:016F3DA8 CD 08 6F 00                                   DCD aBall               ; "@\"Ball\""
.data:016F3DAC 18 00 00 00                                   DCD 0x18
     * */
    BallBallCollision_mBallA_off = 0x18;
    BallBallCollision_mBallB_off = 0x1C;

    // BallLineCollision
    /*
.data:016F4048 85 77 6A 00                                   DCD aMangle             ; "mAngle"
.data:016F404C 78 5E 7C 00                                   DCD aD_8                ; "d"
.data:016F4050 20 00 00 00                                   DCD 0x20
     */
    BallLineCollision_mAngle_off = 0x20;
    BallLineCollision_mPointA_off = 0x28;
    BallLineCollision_mPointB_off = 0x38;

    // BallPointCollision
    /*
.data:016F4174 BA 61 73 00                                   DCD aMpoint             ; "mPoint"
.data:016F4178 A0 FA 7D 00                                   DCD aXDYD               ; "{?=\"x\"d\"y\"d}"
.data:016F417C 20 00 00 00                                   DCD 0x20
     */
    BallPointCollision_mPoint_off = 0x20;

    //SoccerTableSettings
    /*
.data:0188DD40 2E 7C 80 00                                   DCD aMedgerestituti     ; "mEdgeRestitutionFactor"
.data:0188DD44 78 5E 7C 00                                   DCD aD_8                ; "d"
.data:0188DD48 10 00 00 00                                   DCD 0x10
* */
    SoccerTableSettings_mFrictionFactor_off = 0x8; // 摩擦系数
    SoccerTableSettings_mEdgeRestitutionFactor_off = 0x10; // 边缘反弹系数
    SoccerTableSettings_mScoreHeight_off = 0x30;
    SoccerTableSettings_mScoreLine_off = 0x38; // 进球线

    //BaseSoccerBallSettings
    /*
.data:01889904 7A 1A 6B 00                                   DCD aMrestitution       ; "mRestitution"
.data:01889908 78 5E 7C 00                                   DCD aD_8                ; "d"
.data:0188990C 20 00 00 00                                   DCD 0x20
* */
    BaseSoccerBallSettings_mFriction_off = 0x18;
    BaseSoccerBallSettings_mRestitution_off = 0x20;

    // fun
    isInGame_fun_off = 0xAC68AC;
    getCurrentStateId_fun_off = 0x11A0884;
    getMenuStateId_fun_off = 0xB89B84;  //有多个menuStateId,要注意区分, 搜 getPreviousMenuState，在它的上面

    // virtualSize 函数,注意32位要取那个较小的值
    GL_width_off = 0x19D0C80;
    GL_height_off = GL_width_off + 0x4;


    // 通过 ballPositionInPoints_ 定位到
    isTableMode_off = 0x1AA101C;

    mIsInit = true;
    cheto->mDebug->hookSys();
}