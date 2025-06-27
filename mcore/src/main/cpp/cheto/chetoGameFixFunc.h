#ifndef CHETO_GAMEFIXFUNC_H
#define CHETO_GAMEFIXFUNC_H
#include <random>
#include "chetoGameParam.h"
#include "chetoGameData.h"

#if defined(__LP64__)
#define Gl_type double
#else
#define Gl_type float
#endif

#if defined(__LP64__)
#define  isValidPtr(ptr)  \
    ((((u_long)(ptr) > 0xffff )&& ((u_long)(ptr) < 0xffffffff00000000) )? 1 : 0)
#else
#define  isValidPtr(ptr)  \
    ((((((u_long)(ptr) > 0xffff) && (u_long)(ptr) < 0xffff0000) ) )? 1 : 0)
#endif

#define safe_readex(type, resout, point, offset)\
    resout = 0;\
    if( isValidPtr(point) )\
    {\
        resout =  *(type *)(point+offset);\
    }\
    else\
    {\
        /*LOGPOS;*/\
    }
#define safe_read(type, resout, point, offset)\
    type resout = 0;\
    if( isValidPtr(point) )\
    {\
        resout =  *(type *)(point+offset);\
    }\
    else\
    {\
        /*LOGPOS;*/\
    }

// 那些基楚数据
class chetoCalc;
class chetoGameFixFunc {

public:
    chetoGameFixFunc(chetoCalc* calc);

public:
    bool isEqual(double a1, double a2);
    bool isSimilar(double a1, double a2);       // 相似但不相等，两者相差小于1.0E-4，但大于 1.0E-11
    double randomProbability(double min, double max);
    bool randomBool(double min, double max); // 为true的概率为[min, max]

public:
    chetoGameParam *mGP;
    chetoGameData *mCGD;
    chetoCalc* mCalc;

    // 随机数生成器
    std::mt19937 rng;
    // [min, max) 的浮点数分布
    std::uniform_real_distribution<double> dist;
};

#endif