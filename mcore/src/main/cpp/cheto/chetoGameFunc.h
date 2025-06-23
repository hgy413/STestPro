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

    u_long getGlobalClass(char* clzName);
    u_long getClassFunc(u_long a1, u_long funNameOffset);

    u_long countByEnumeratingWithState(u_long a1, u_long* result);

    // 坐标转换，sub命名以carrom_6.0.8坐标命名
    void nodeToParentTransform(Gl_type *Transform_out, u_long node_v);

    // 自实现
    double cc_time(u_long collision);
    u_long cc_objectAtIndex(u_long a1, int index);
    bool cc_isMoving(u_long ball);
    bool cc_isMovingOrSpinning(u_long ball);
};


#endif //CHETO_GAMEFUNC_H
