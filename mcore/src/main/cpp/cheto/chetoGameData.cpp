#include "chetoGameData.h"
#include "sk_jni.h"
#include "chetoCalc.h"

chetoGameData::chetoGameData() {

}

chetoGameData::~chetoGameData() {

}

void chetoGameData::initRemoteData(u_long so_base, std::string so_name) {
    if (mIsInit) {
        return;
    }
    sobase = so_base;
    soname = so_name;
    RLOGE("initRemoteData sobase: 0x%lx, soname:%s", sobase, soname.c_str());

    gameManager_add_off = 0x1A1D350; // sharedGameplayManager

    mIsInit = true;
    cheto->mDebug->hookSys();
}