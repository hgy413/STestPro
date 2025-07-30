#include "chetoDebugHandleCollision.h"
#include "chetoCalc.h"
#include "chetoDebug.h"
#include "chetoGameFunc.h"
#include "mystack.h"

HOOK_DEF(void, handleCollision, u_long table_v, char** a2, u_long collision) {
    RLOGE("handleCollision:table_v:%lx[%lx],collision:%lx", table_v, cheto->mCGF->table(), collision);
    orig_handleCollision(table_v, a2, collision);
}

chetoDebugHandleCollision::chetoDebugHandleCollision(chetoDebug *debug) {
    mDebug = debug;
    mCALC = debug->mCALC;
    mCGF = mCALC->mCGF;
}

u_long handleCollision_off = 0;
void chetoDebugHandleCollision::hook() const {
    // 在这里实现hook逻辑
    if (strstr(mCALC->mCGF->mCGD->soname.c_str(), "-961.so")) {
        //36.4.1
        handleCollision_off = 0xF3C530;
    }

    // hook
    u_long sobase = mCALC->mCGF->mCGD->sobase;
    if (handleCollision_off) {
        shadowhook_hook_func_addr((void *) (sobase + handleCollision_off),
                                  (void *) new_handleCollision,
                                  (void **) &orig_handleCollision);
    }
}

