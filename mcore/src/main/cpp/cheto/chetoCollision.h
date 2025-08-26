#ifndef CHETO_COLLISION_H
#define CHETO_COLLISION_H

#include <sys/types.h>
#include "chetoCalcBackUp.h"

class chetoCalc; // 前向声明

enum CollisionType {
    Collision_NULL = 0,
    Collision_BallBall = 1,
    Collision_BallLine = 2,
    Collision_BallPoint = 3
};

class chetoCollision {
protected:
    chetoCollision(CollisionType type) : mType(type), mTime(DBL_MAX), mForce(DBL_MAX) {}

public:
    CollisionType mType;
    double        mTime;
    double        mForce;  // 碰撞力道，暂未使用

    // 虚拟比较函数，子类需要实现
    virtual bool cmpSysCollision(u_long collision_v, chetoCalc* calc) = 0;
    virtual ~chetoCollision() {} // 虚析构函数
};
typedef chetoCollision* chetoCollisionPtr;

class chetoBallBallCollision : public chetoCollision {
public:
    chetoBallBallCollision() ;

public:
    chetoBkBallPtr mBallA;  // 球A指针（拷贝数据）
    chetoBkBallPtr mBallB;  // 球B指针（拷贝数据）

    // 实现比较函数
    virtual bool cmpSysCollision(u_long collision_v, chetoCalc* calc) override;
};

class chetoBallLineCollision : public chetoCollision {
public:
    chetoBallLineCollision() ;

public:
    chetoBkBallPtr mBall;  // 碰撞球指针（拷贝数据）
    double mAngle;         // 线碰撞角度
    double mPointA[2];
    double mPointB[2];

    // 实现比较函数
    virtual bool cmpSysCollision(u_long collision_v, chetoCalc* calc) override;
};

class chetoBallPointCollision : public chetoCollision {
public:
    chetoBallPointCollision() ;

public:
    chetoBkBallPtr mBall;  // 碰撞球指针（拷贝数据）
    double mPoint[2];     // 点碰撞位置

    // 实现比较函数
    virtual bool cmpSysCollision(u_long collision_v, chetoCalc* calc) override;
};

#endif