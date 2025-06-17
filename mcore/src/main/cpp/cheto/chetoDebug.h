#ifndef CHETO_DEBUG_H
#define CHETO_DEBUG_H
#include "sk_jni.h"

class chetoCalc;
class chetoDebug {
public:
    chetoDebug(chetoCalc* calc);
    ~chetoDebug();

    void initHookSys();
    void hookSys();

public:
    bool mIsEnableDebug = true;                  // 总开关
    bool mIsInitHook = false;
    chetoCalc* mCALC;
};


#endif //CHETO_DEBUG_H
