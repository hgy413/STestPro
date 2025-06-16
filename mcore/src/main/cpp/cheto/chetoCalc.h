#ifndef CHETO_CALC_H
#define CHETO_CALC_H

#include "chetoGameData.h"
#include "chetoGameFunc.h"
#include "chetoDebug.h"

class chetoCalc {
public:
    chetoCalc(double width, double height);
    ~chetoCalc();

public:
    void setScreenInfo(double width, double height);

public:
    chetoGameFunc* mCGF;
    chetoDebug* mDebug;

    double mWidth;
    double mHeight;
};

#endif // CHETO_CALC_H