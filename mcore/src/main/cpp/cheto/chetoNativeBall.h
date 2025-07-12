#pragma once

#include <vector>
#include "cJSON.h"


class chetoPoint {
public:
    chetoPoint();
    chetoPoint(double x, double y);
    void setPoint(double x, double y);
    void reset();
    cJSON* toJson();

public:
    double x;
    double y;
};
typedef chetoPoint* chetoPtr;

class chetoRect {
public:
    chetoRect();
    void setRect(double l, double t, double r, double b);
    void reset();
    cJSON* toJson();

public:
    double left;
    double top;
    double right;
    double bottom;
};

// 用于上传给java的一个球数据
class chetoBall {
public:
    chetoBall();
    ~chetoBall();
    void reset();
    cJSON* toJson();

public:
    int mIndex;                     // 在 mPuck中的索引
    int mNumber;                    // 球的编号
    double mRadius;                 // 球的半径
    std::vector<chetoPtr> mPts;     // 球在一次运行计算中，所有碰撞的坐标点
    int mTeamType;                  // 0我方球 1对手球 2小足球
    bool mIsSelected;                // 是否被选中，作为击球点
};

// 用于上传给java的 table数据
class chetoTable {
public:
    chetoTable();
    void reset();
    cJSON* toJson();

public:
    bool mIsInGame;
    bool mIsTableMode;      // 是否是平板模式
    bool mFlipped = false;  // 对手先出手，mFlipped 为 1，我方先出手为0
    double mAngle;          // 当前击球角度,这只是一个临时值，因为人手会抖动，所以肯定会有小变化，用于画线验证一下
    std::vector<chetoPtr>  mTableShape; // 球桌的形状, 这个是一个vector, 里面存放的是chetoPoint
};

class chetoNativeBall {
public:
    chetoNativeBall();
    void reset();
    void addPosition(int index, int number, double radius, int teamType, bool isSelected, double x, double y);
    char* toJson(); // 注意外部要free

public:
    chetoBall mBalls[30];            // 30个球的数据, 球的索引就是number
    int mBallCount;                  // 最多30个球，
    chetoTable mTableInfo;          // table相关信息
};