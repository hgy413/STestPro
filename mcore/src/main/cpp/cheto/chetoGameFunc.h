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
};


#endif //CHETO_GAMEFUNC_H
