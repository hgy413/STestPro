#include "chetoGameFunc.h"

chetoGameFunc::chetoGameFunc(chetoCalc* calc) : chetoGameFixFunc(calc) {
    mCGD = new chetoGameData();
}

chetoGameFunc::~chetoGameFunc() {
    delete mCGD;
}