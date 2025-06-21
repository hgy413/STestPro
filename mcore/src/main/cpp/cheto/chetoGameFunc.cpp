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

u_long chetoGameFunc::table() {
    u_long GameManager_v = gameManager();
    if (isValidPtr(GameManager_v)) {
        safe_read(u_long, table_v, GameManager_v, mCGD->table_off)
        return table_v;
    }
    return 0;
}



// 自实现
u_long chetoGameFunc::cc_countByEnumeratingWithState(u_long a1, u_long* result) {
    safe_read(u_long, count, a1, sizeof(u_long));
    if (result[0] < count) {
        result[0] = count;
        safe_readex(u_long, result[1], a1, 3 * sizeof(u_long));
        //result[1] = *(u_long *) (a1 + 3 * sizeof(u_long)); // indexOfObject的首地址
        result[2] = a1;
        return count;
    }
    return 0;
}

double chetoGameFunc::cc_time(u_long collision) {
    if (isValidPtr(collision)) {
        double time_v = 0;
        safe_readex(double, time_v, collision, 0x8);
        return time_v;
    }
    return 0;
}