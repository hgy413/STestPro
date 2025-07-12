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

    mainManager_add_off = 0x1A27380; // sharedMainManager
    gameManager_add_off = 0x1A1D350; // sharedGameplayManager
    menuManager_add_off = 0x1A31FEC; // sharedMenuManager
    adsManager_add_off = 0x1A5CF0C;  // sharedAdsManager
    userInfo_add_off = 0x1A59E60;    // sharedUserInfo

    getGlobalClass_fun_off = 0x11A4FE4;
    getClassFunc_fun_off = 0x11A6808;

    // mainManager
    /*
.data:0174B210 E9 6B 70 00                                   DCD aMstatemanager      ; "mStateManager"
.data:0174B214 90 49 73 00                                   DCD aStatemanager       ; "@\"StateManager\""
.data:0174B218 84 02 00 00                                   DCD stru_280.st_value
 * */
    stateManager_off = 0x284; // 注意，它和 8 ball不同，8 ball是从gameManager中获得，它是从mainManager中获得

    // gameManager
    /*
 .data:01705500 4C DC 6E 00                                   DCD aTable_1            ; "_table"
.data:01705504 F9 33 73 00                                   DCD aTable_3            ; "@\"Table\""
.data:01705508 C4 02 00 00                                   DCD stru_2C0.st_value
     * */
    table_off = 0x2C4;// getTable
    soccerControls_off = 0x2C8;

    /*
通过 ballPositionInPoints 定位到
int *sub_133F2F4()
{
  return &dword_1A7F3F4;
}
     * */
    key_add_off = 0x1A7F3F4;

    // UserInfo
    UserInfo_mIsPayingCustomer_off = 0x100; // mIsPayingCustomer

    // SoccerControls
    SoccerControls_virtualPowerCenter_off = 0x290;
    SoccerControls_virtualPowerPoint_off = 0x2B0;

    // Table
    Table_mTeam1_off = 0x288;
    Table_mTeam2_off = 0x28C;
    /*
.data:0188C7FC 97 B3 70 00                                   DCD aMplaygroundnod     ; "mPlaygroundNode"
.data:0188C800 F2 C1 71 00                                   DCD aCcnode_0           ; "@\"CCNode\""
.data:0188C804 94 02 00 00                                   DCD stru_290.st_value
     * */
    Table_mPlaygroundNode_off = 0x294;

    /*
.data:0188C82C 39 70 71 00                                   DCD aMballs             ; "mBalls"
.data:0188C830 93 C1 79 00                                   DCD aNsmutablearray_1   ; "@\"NSMutableArray\""
.data:0188C834 A4 02 00 00                                   DCD stru_2A0.st_value*/
    Table_mBalls_off = 0x2A4; // getBalls
    Table_mSelectedBall_off = 0x2A8;
    Table_mTableShape_off = 0x2AC; // mTableShape
    Table_mWasSomethingMoving_off = 0x2C1;
    Table_mFlipped_off = 0x2D6; // 这个是bool类型的，表示是否翻转了
    Table_minPower_off = 0x320;
    Table_maxPower_off = 0x328;

    // SoccerTeamSettings
    /*
.data:01865D50 67 C3 68 00                                   DCD aMproperties        ; "mProperties"
.data:01865D54 C2 E2 6F 00                                   DCD aTeamproperties_1   ; "@\"TeamProperties\""
.data:01865D58 20                                            DCB 0x20
     * */
    SoccerTeamSettings_mProperties_off = 0x20;

    // TeamProperties
    /*
.data:01866338 44 5B 7D 00                                   DCD aValues             ; "values"
.data:0186633C 75 3D 80 00                                   DCD a3d_0               ; "[3d]"
.data:01866340 08                                            DCB    8
     * */
    TeamProperties_values_off = 0x8;
    TeamProperties_levels_off = 0x20;

    // Ball
    /*
.data:016B2330 5C 61 72 00                                   DCD aPosition           ; "position"
.data:016B2334 44 CD 7D 00                                   DCD aXDYD               ; "{?=\"x\"d\"y\"d}"
.data:016B2338 08 00 00 00                                   DCD 8
     */
    Ball_position_off = 0x08;
    Ball_velocity_off = 0x18;
    Ball_spin_off = 0x28;
    Ball_radius_off = 0x40;
    Ball_number_off = 0x58;
    Ball_state_off = 0x5c;
    Ball_modified_off = 0x60;
    Ball_movable_off = 0x61;
    /*
.data:016A0260 96 7F 7A 00                                   DCD aTeamid_0           ; "teamId"
.data:016A0264 2E DC 6E 00                                   DCD aI804               ; "i8@0:4"
     * */
    Ball_team_off = 0x70; //TeamSettingsProtocol结构体，它的第一个参数是 teamId

    // transform
    GL_width_off = 0x19ABBBC;
    GL_height_off = GL_width_off + 0x4;
    _transform_off = 0x1a8;
    _position_off = 0x1d8;
    _parent_off = 0x1fc;
    /*
.data:01987CE4 15 33 70 00                                   DCD aIstransformdir     ; "_isTransformDirty"
.data:01987CE8 4A A2 78 00                                   DCD aC_2                ; "c"
.data:01987CEC 4C 02 00 00                                   DCD stru_240.st_info
     */
    _isTransformDirty_off = 0x24c;

    // fun
    isInGame_fun_off = 0xabfef0;
    getCurrentStateId_fun_off = 0x1192980;
    getMenuStateId_fun_off = 0xb813f4; //有多个menuStateId,要注意区分


    mIsInit = true;
    cheto->mDebug->hookSys();
}