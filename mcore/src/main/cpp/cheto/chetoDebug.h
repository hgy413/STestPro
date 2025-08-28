#ifndef CHETO_DEBUG_H
#define CHETO_DEBUG_H
#include "sk_jni.h"
#include "chetoCalcBackUp.h"
#include "chetoDebugProcessVisualsRequired.h"
#include "chetoDebugAngle.h"
#include "chetoDebugAds.h"
#include "chetoDebugTransform.h"
#include "chetoDebugFirstCollision.h"
#include "chetoDebugHandleCollision.h"
#include "chetoDebugRotateBalls.h"

class chetoCalc;
class chetoDebug {
public:
    chetoDebug(chetoCalc* calc);
    ~chetoDebug();

public:
    // 通用打印
    void printCmpTable(std::string strTAG, u_long tableA, u_long tableB);
    void printCmpOsTable(std::string strTAG, u_long table, chetoCalcBackUp* BK);
    void printCmpOsBall(std::string strTAG, u_long ball, chetoBkBallPtr ptr);
    void printCmpBall(std::string strTAG, u_long ballA, u_long ballB);
    void printOwnBall(std::string strTAG, chetoBkBallPtr ptr);
    void printSysBall(std::string strTAG, u_long ball);

private:
    std::string printCmpOsBall_s(std::string strTAG, u_long ball, chetoBkBallPtr ptr);
    std::string printCmpBall_s(std::string strTAG, u_long ballA, u_long ballB);
    std::string printOwnBall_s(std::string strTAG, chetoBkBallPtr ptr);
    std::string printSysBall_s(std::string strTAG, u_long ball);
    std::string printBallInfo_s(std::string strTAG, int number, double *position,
                                double *velocity, double *spin,  double mass, int state, bool modified, bool movable,
                                double friction, double restitution);
    bool isSimilar(double a1, double a2);       // 相似但不相等，两者相差小于1.0E-4，但大于 1.0E-11
    bool isEqual(double a1, double a2);

public:
    void hookSys();

public:
    bool mIsEnableDebug = true;                  // 总开关
    bool mIsInitHook = false;

    chetoDebugProcessVisualsRequired* mPVR;     // 处理process_visualsRequired这个函数内部的所有hook
    chetoDebugAngle* mAngle;                    // 处理角度相关的hook
    chetoDebugAds* mAds;                        // 处理广告相关的hook
    chetoDebugTransform* mTransform;            // 处理坐标变换相关的hook
    chetoDebugFirstCollision* mFirstCollision; // 处理碰撞检测相关的hook
    chetoDebugHandleCollision* mHandleCollision; // 处理HandleCollision相关的hook
    chetoDebugRotateBalls* mRotateBalls;       // 处理球旋转相关的hook
    chetoCalc* mCALC;
};

#endif //CHETO_DEBUG_H
