#ifndef CHETO_CALC_H
#define CHETO_CALC_H

#include "chetoGameData.h"
#include "chetoGameFunc.h"
#include "chetoDebug.h"
#include "chetoNativeBall.h"
#include "chetoCalcBackUp.h"

class chetoCalc {
public:
    chetoCalc(double width, double height);
    ~chetoCalc();

public:
    void setScreenInfo(double width, double height);

public:
    chetoGameFunc* mCGF;
    chetoCalcBackUp* mBK;
    chetoDebug* mDebug;

    chetoNativeBall* mTableBD;
    chetoNativeBall* mScreenBD;

    double mWidth;
    double mHeight;
};

#endif // CHETO_CALC_H