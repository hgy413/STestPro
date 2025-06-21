#ifndef CHETO_GAMEFUNC_H
#define CHETO_GAMEFUNC_H

#include "chetoGameData.h"
#include "chetoGameFixFunc.h"

class chetoCalc;
class chetoGameFunc : public chetoGameFixFunc {
public:
    chetoGameFunc(chetoCalc* calc);
    ~chetoGameFunc();

    u_long gameManager();

    // table
    u_long table();


    // 自实现
    u_long cc_countByEnumeratingWithState(u_long a1, u_long* a3);
    double cc_time(u_long collision);
};


#endif //CHETO_GAMEFUNC_H
