#ifndef CHETO_COLLISION_H
#define CHETO_COLLISION_H

#include <sys/types.h>
#include "chetoCalcBackUp.h"

enum CollisionType {
    Collision_NULL = 0,
    Collision_BallBall = 1,
    Collision_BallLine = 2,
    Collision_BallPoint = 3
};

class chetoCollision {
protected:
    chetoCollision(CollisionType type) : mType(type), mTime(DBL_MAX) {}

public:
    CollisionType mType;
    double        mTime;
};

class chetoBallBallCollision : public chetoCollision {
public:
    chetoBallBallCollision() ;

public:
    chetoBkBallPtr mBallA;  // 球A指针（拷贝数据）
    chetoBkBallPtr mBallB;  // 球B指针（拷贝数据）
};

class chetoBallLineCollision : public chetoCollision {
public:
    chetoBallLineCollision() ;

public:
    chetoBkBallPtr mBall;  // 碰撞球指针（拷贝数据）
    double mAngle;         // 线碰撞角度
};

class chetoBallPointCollision : public chetoCollision {
public:
    chetoBallPointCollision() ;

public:
    chetoBkBallPtr mBall;  // 碰撞球指针（拷贝数据）
    double mPoint[2];     // 点碰撞位置
};

#endif