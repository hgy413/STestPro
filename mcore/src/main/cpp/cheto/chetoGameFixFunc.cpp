#include "chetoGameFixFunc.h"

chetoGameFixFunc::chetoGameFixFunc(chetoCalc* calc) {
    mCalc = calc;
    // 使用随机设备初始化随机数生成器
    rng.seed(std::random_device()());
}

bool chetoGameFixFunc::isEqual(double a1, double a2) {
    return fabs(a1 - a2) <= 1.0E-12;
}

bool chetoGameFixFunc::isSimilar(double a1, double a2) {
    // 1.0E-4:0.000100000000000, 1.0E-11:0.000000000001000（-63.500000000009990）
    if (fabs(a1 - a2) < 1.0E-4 && fabs(a1 - a2) > 1.0E-12) {
        return true;
    }
    return false;
}

double chetoGameFixFunc::randomProbability(double min, double max) {
    // 为分布设定新的范围
    std::uniform_real_distribution<double>::param_type newParams(min, max);
    dist.param(newParams);

    // 从指定范围获取随机浮点数
    return dist(rng);
}

bool chetoGameFixFunc::randomBool(double min, double max) {
    double threshold = randomProbability(min, max);
    double value = randomProbability(0, 1.0);  // [0, 1)范围的随机浮点数
    return value < threshold;
}