#ifndef CHETO_CALC_H
#define CHETO_CALC_H

#include "chetoGameParam.h"
#include "chetoGameData.h"
#include "chetoGameFunc.h"
#include "chetoDebug.h"
#include "chetoNativeBall.h"
#include "chetoCueProperty.h"
#include "chetoCalcBackUp.h"

class chetoCalc {
public:
    chetoCalc(double width, double height);
    ~chetoCalc();

public:
    static void* s_routine_calc(void* arg);
    void routine_calc();
    virtual void routine_calc_ex();

    virtual void handleCollisionBeforeCond();
    u_long handleCollisionBefore();

    bool isCanCalcCore();
    bool isCanCalc(); // 为真继续，为false执行还原，清空
    void exitLoop(u_long ret);

public:
    void addBallPosition(chetoBkBallPtr ball, int index);
    void addAllBallPosition();
    void tableBD2ScreenBD();
    void setScreenInfo(double width, double height);

public:
    chetoGameParam* mGP;
    chetoGameFunc* mCGF;
    chetoCueProperty* mCuePty;
    chetoCalcBackUp* mBK;
    chetoDebug* mDebug;

    chetoNativeBall* mTableBD;
    chetoNativeBall* mScreenBD;

    double mWidth;
    double mHeight;

    double mDeltaAllSecond = 0.0f;
    bool mIsAddFirstPositions = false;
};

#endif // CHETO_CALC_H