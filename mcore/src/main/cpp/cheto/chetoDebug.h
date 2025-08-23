#ifndef CHETO_DEBUG_H
#define CHETO_DEBUG_H
#include "sk_jni.h"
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

    void hookSys();

public:
    bool mIsEnableDebug = true;                  // 总开关
    bool mIsInitHook = false;

    chetoDebugProcessVisualsRequired* mPVR;     // 处理process_visualsRequired这个函数内部的所有hook
    chetoDebugAngle* mAngle;                    // 处理角度相关的hook
    chetoDebugAds* mAds;                        // 处理广告相关的hook
    chetoDebugTransform* mTransform;            // 处理坐标变换相关的hook
    chetoDebugFirstCollision* mFirstCollision;  // 处理碰撞检测相关的hook
    chetoDebugHandleCollision* mHandleCollision; // 处理HandleCollision相关的hook
    chetoDebugRotateBalls* mRotateBalls;       // 处理球旋转相关的hook
    chetoCalc* mCALC;
};

#endif //CHETO_DEBUG_H
