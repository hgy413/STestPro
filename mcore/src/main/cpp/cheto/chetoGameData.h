#ifndef CHETO_GAMEDATA_H
#define CHETO_GAMEDATA_H

#include <string>

class chetoGameData {
public:
    chetoGameData();
    ~chetoGameData();

    void initRemoteData(u_long so_base, std::string so_name);

public:
    std::string soname = "";
    u_long sobase = 0;
    u_long mainManager_add_off = 0;
    u_long gameManager_add_off = 0;
    u_long menuManager_add_off = 0;
    u_long adsManager_add_off = 0;
    u_long userInfo_add_off = 0;

    u_long getGlobalClass_fun_off = 0;
    u_long getClassFunc_fun_off = 0;

    // mainManager
    u_long MainManager_mStateManager_off = 0;

    // gameManager
    u_long GameplayManager__gameplayController_off = 0;
    u_long GameplayManager__table_off = 0;
    u_long GameplayManager_mSoccerControls_off = 0; // mSoccerControls
    u_long GameplayManager__gameMode_off = 0;



    // UserInfo
    u_long UserInfo_mIsPayingCustomer_off = 0; // mIsPayingCustomer

    // SoccerControls
    u_long SoccerControls_virtualPowerCenter_off = 0; // virtualPowerCenter
    u_long SoccerControls_virtualPowerPoint_off = 0; // virtualPowerPoint

    // Table
    // 方案一, carrom旧方案
    u_long Table_mTableSettings_off = 0;
    u_long Table_mTeam1_off = 0;
    u_long Table_mTeam2_off = 0;
    u_long Table_mPlaygroundNode_off = 0;
    u_long Table_mBalls_off = 0;
    u_long Table_mSelectedBall_off = 0;
    u_long Table_mTableShape_off = 0;
    u_long Table_mBallBallCollisionEvent_off = 0;
    u_long Table_mBallCushionCollisionEvent_off = 0;
    u_long Table_mWasSomethingMoving_off = 0;
    u_long Table_mFlipped_off = 0;
    u_long Table__shotGoalState_off = 0;
    u_long Table__minPower_off = 0;
    u_long Table__maxPower_off = 0;

    // SoccerTeamSettings
    u_long SoccerTeamSettings_mProperties_off = 0; // mProperties

    // TeamProperties
    u_long TeamProperties_values_off = 0; // values [3d]对应 getPowerProperty，getAimProperty,getTimeProperty
    u_long TeamProperties_levels_off = 0; // levels [3d]对应 getPowerLevel，getAimLevel,getTimeLevel

    // Ball
    u_long Ball_position_off = 0;
    u_long Ball_velocity_off = 0;
    u_long Ball_spin_off = 0;
    u_long Ball_radius_off = 0;
    u_long Ball_mass_off = 0;
    u_long Ball_number_off = 0;
    u_long Ball_state_off = 0;
    u_long Ball_modified_off = 0;
    u_long Ball_movable_off = 0;
    u_long Ball_settings_off = 0; // BaseSoccerBallSettings
    u_long Ball_team_off = 0;

    // transform
    u_long CCNode__transform_off = 0;
    u_long CCNode__position_off = 0;
    u_long CCNode__parent_off = 0;
    u_long CCNode__isTransformDirty_off = 0;

    //collision
    u_long Collision_mTime_off = 0;
    u_long Collision_mForce_off = 0;

    //BallCollision
    u_long BallCollision_mBall_off = 0;

    // BallBallCollision
    u_long BallBallCollision_mBallA_off = 0;
    u_long BallBallCollision_mBallB_off = 0;

    // BallLineCollision
    u_long BallLineCollision_mAngle_off = 0;
    u_long BallLineCollision_mPointA_off = 0;
    u_long BallLineCollision_mPointB_off = 0;

    // BallPointCollision
    u_long BallPointCollision_mPoint_off = 0;

    //SoccerTableSettings
    u_long SoccerTableSettings_mFrictionFactor_off = 0;
    u_long SoccerTableSettings_mEdgeRestitutionFactor_off = 0;
    u_long SoccerTableSettings_mScoreHeight_off = 0;
    u_long SoccerTableSettings_mScoreLine_off = 0;

    //BaseSoccerBallSettings
    u_long BaseSoccerBallSettings_mFriction_off = 0;
    u_long BaseSoccerBallSettings_mRestitution_off = 0;


    // fun
    u_long isInGame_fun_off = 0;
    u_long getCurrentStateId_fun_off = 0;
    u_long getMenuStateId_fun_off = 0;

    u_long GL_width_off  = 0;
    u_long GL_height_off = 0;

    // other
    u_long isTableMode_off = 0;

public:
    bool mIsInit = false;

};


#endif //CHETO_GAMEDATA_H
