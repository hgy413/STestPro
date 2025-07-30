#include "chetoDebugHandleCollision.h"
#include "chetoCalc.h"
#include "chetoDebug.h"
#include "chetoGameFunc.h"
#include "mystack.h"

chetoDebugHandleCollision::chetoDebugHandleCollision(chetoDebug *debug) {
    mDebug = debug;
    mCALC = debug->mCALC;
    mCGF = mCALC->mCGF;
}

void chetoDebugHandleCollision::hook() const {
    // 在这里实现hook逻辑
}

