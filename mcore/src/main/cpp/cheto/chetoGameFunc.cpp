#include "chetoGameFunc.h"

chetoGameFunc::chetoGameFunc(chetoCalc* calc) : chetoGameFixFunc(calc) {
    mCGD = new chetoGameData();
}

chetoGameFunc::~chetoGameFunc() {
    delete mCGD;
}

u_long chetoGameFunc::gameManager() {
    if (!mCGD->mIsInit) {
        return 0;
    }

    if (mCGD->gameManager_add_off) {
        safe_read(u_long, gameManager_v, mCGD->sobase, mCGD->gameManager_add_off)
        return gameManager_v;
    }

    return 0;
}