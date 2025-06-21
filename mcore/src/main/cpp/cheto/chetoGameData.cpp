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
    getGlobalClass_fun_off = 0x11A4FE4;
    getClassFunc_fun_off = 0x11A6808;

    /*
 .data:01705500 4C DC 6E 00                                   DCD aTable_1            ; "_table"
.data:01705504 F9 33 73 00                                   DCD aTable_3            ; "@\"Table\""
.data:01705508 C4 02 00 00                                   DCD stru_2C0.st_value
     * */
    table_off = 0x2C4;// getTable

    mIsInit = true;
    cheto->mDebug->hookSys();
}