#ifndef CHETO_GAMEFUNC_H
#define CHETO_GAMEFUNC_H

#include "chetoGameData.h"
#include "chetoGameFixFunc.h"
#include "chetoCalcBackUp.h"
#include "chetoCollision.h"

class chetoCalc;
class chetoGameFunc : public chetoGameFixFunc {
public:
    chetoGameFunc(chetoCalc* calc);
    ~chetoGameFunc();

    u_long mainManager();
    u_long gameManager();
    u_long menuManager();
    u_long adsManager();
    u_long userInfo();
    u_long stateManager();

    // menu
    int getMenuStateId();

    // userInfo
    void setIsPayingCustomer(bool isPayingCustomer);

    // table
    u_long table();
    u_long soccerControls();
    u_long playgroundNode(); // mTableNode
    bool wasSomethingMoving(); // mWasSomethingMoving
    u_long selectedBall();
    u_long tableShape(); //vector<MCNumberPoint>
    int getTeamType(u_long ball); // 获取球的队伍类型

    //SoccerTableSettings
    u_long soccerTableSettings();
    double  frictionFactor();
    double  edgeRestitutionFactor();
    double  scoreHeight();
    double  scoreLine();

    //BaseSoccerBallSettings
    u_long baseSoccerBallSettings(u_long ball);
    double friction(u_long baseSoccerBallSettings_v);
    double restitution(u_long baseSoccerBallSettings_v);

    // ball
    bool onTable(u_long ball); // 是否在桌子上
    u_long getBallByNumber(u_long table_v, int index);

    // angle + power
    void calcFirstVelocity_my(double* startVelocity, double* startSpin,
                              int selectBallNum, double angle, double power);
    double getControlsPower(); // 这应该是真实计算power的函数
    double getControlsAngle(); // 这应该是真实计算angle的函数
    double fixControlsAngle(double angle);
    double truncateValue(double value);
    double getAngle();
    double getPower(); // 这个函数是计算power的函数，但不是真实的power
    bool hasEnoughPower(); // 是否有足够的力量
    double calculateFinalPower_forBall(int number, double power);
    double safe_atan(double dx, double dy);

    u_long getGlobalClass(char* clzName);
    u_long getClassFunc(u_long a1, u_long funNameOffset);

    bool isInGame(); // 保证在对局中，可能会崩，建议使用 getMenuStateId判断
    int getCurrentStateId();
    bool isOnGoldenShotGame();

    u_long countByEnumeratingWithState(u_long a1, u_long* result);

    // 坐标转换，sub命名以carrom_6.0.8坐标命名
    Gl_type *convert_sub(Gl_type *result, Gl_type a2, Gl_type a3, Gl_type a4, Gl_type a5, Gl_type a6,
                        Gl_type a7, Gl_type a8, Gl_type a9);
    void node_sub(Gl_type *Transform_out, Gl_type A0, Gl_type A1, Gl_type A2, Gl_type A3, Gl_type A4, Gl_type A5,
                  Gl_type B0, Gl_type B1, Gl_type B2, Gl_type B3, Gl_type B4, Gl_type B5);
    void nodeToWorldTransform(Gl_type *Transform, u_long PlaygroundNode);
    void nodeToParentTransform(Gl_type *Transform_out, u_long node_v);
    void convertToWorldSpace(Gl_type *World_positon, u_long PlaygroundNode, Gl_type Table_X, Gl_type Table_Y);
    void Table_Positon_2_GL_Position(Gl_type *GL_x, Gl_type *GL_y, double Node_x, double Node_y);
    void GL_Positon_2_Screen_Position(Gl_type *Screen_x, Gl_type *Screen_y, Gl_type Gl_X, Gl_type Gl_Y,
                                      double Screen_width, double Screen_height);

    //基于chetoBkBall的实现
    //   注意：返回的 chetoCollisionPtr 对象需要调用者负责释放内存
    double getTimeB2Ball_my(chetoBkBallPtr moveBall_v, chetoBkBallPtr ball_v, double time);
    double getTimeB2Line_my(chetoBkBallPtr moveBall_v,
                            double pointStartX,
                            double pointStartY,
                            double pointEndX,
                            double pointEndY,
                            double movingTime_v);
    double getTimeB2Point_my(chetoBkBallPtr movingBall, double pointX, double pointY, double movingTime_v);
    void adjustSpinZWithAngle_my(chetoBkBallPtr ball, double angle);
    void updateVelocity_ballA_ballB_my(chetoBkBallPtr ballA, chetoBkBallPtr ballB);
    void updateVelocitySpin_BallLine_my(chetoBkBallPtr ball, double angle, double edgeRestitutionFactor);
    void handleRotate_my(chetoBkBallPtr ball_v, double oneLoopTime, double frictionFactor);
    void checkGoal_all_my(chetoCalcBackUp* BK, u_long table_v);

    chetoCollisionPtr findFirstCollision_my(chetoCalcBackUp* BK, u_long table_v,  double oneLoopTime);
    chetoCollisionPtr findFirstCollisionBall_timeSliceFraction_my(chetoCalcBackUp* BK, u_long table_v,  chetoBkBallPtr moveBall_v, double remainTime);
    void handleCollision_easy_my(u_long table_v, chetoCollisionPtr collision);
    int checkGoal_my(u_long table_v, chetoBkBallPtr ball_v);
    bool rotateBalls_visualRequired_my(chetoCalcBackUp* BK, u_long table_v, double oneLoopTime, bool isSpin);
    bool process_visualsRequired_my(chetoCalcBackUp* BK, u_long table_v, double oneLoopTime, bool isSpin, std::function<void(chetoBkBallPtr)> callback = nullptr);


    // 自实现
    double cc_time(u_long collision);
    void cc_setTime(u_long collision, double time);
    u_long cc_count(u_long a1); // arm64是返回64位
    u_long cc_objectAtIndex(u_long a1, u_long index);
    bool cc_isMoving(u_long ball);
    bool cc_isMovingOrSpinning(u_long ball);
    void cc_move(u_long ball_v, double moveTime);
    void cc_stop(u_long ball_v);
    void cc_ballPositionInPoints(Gl_type *World_positon, u_long table_v, u_long ball);
    bool cc_onTable(u_long ball);
    double cc_getTimeB2Ball( u_long moveBall_v, u_long ball_v, double time);
    double cc_getTimeB2Line(u_long moveBall_v, double pointStartX, double pointStartY,
                            double pointEndX, double pointEndY, double movingTime_v);
    double cc_getTimeB2Point(u_long moveBall_v, double pointX, double pointY, double movingTime_v);
    u_long cc_findFirstCollision(double oneLoopTime);
    u_long cc_findFirstCollisionBall_timeSliceFraction(u_long table_v, u_long moveBall_v, double remainTime);
    long long cc_get_monotonic_time_ns();
    void cc_adjustSpinZWithAngle(u_long ball, double angle); // // 调整球的Z轴旋转值基于给定角度
    bool cc_isKindOfClass(u_long obj, u_long clssObj);
    void cc_updateVelocity_ballA_ballB(u_long ballA, u_long ballB);
    void cc_updateVelocitySpin_BallLine(u_long ball, double angle, double edgeRestitutionFactor);
    void cc_checkGoal_all(u_long table_v);
    int cc_checkGoal(u_long table_v, u_long ball_v);

    void cc_handleCollision(u_long table_v,  u_long collision_v);
    // 尝试简化 cc_handleCollision
    void cc_handleCollision_easy(u_long table_v,  u_long collision_v);
    void cc_handleRotate(u_long ball_v, double oneLoopTime, double frictionFactor);

    bool cc_rotateBalls_visualRequired(u_long table_v, double oneLoopTime, bool isSpin);
    bool cc_process_visualsRequired(u_long table_v, double oneLoopTime, bool isSpin);

};


#endif //CHETO_GAMEFUNC_H
