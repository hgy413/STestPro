#pragma once

#include "chetoCalcBackUp.h"

enum CollisionType {
    Collision_NULL = 0,
    Collision_BallBall = 1,
    Collision_BallLine = 2,
    Collision_BallPoint = 3
};

// .data:016CC774 D8 43 73 00                                   DCD aCollision          ; "Collision"
class chetoCollision {
public:
    chetoCollision();

    void reset();

public:
    CollisionType mType = Collision_NULL;
    double mTime;
    double mForce;
};

//.data:016CC8F8 ED 47 68 00                                   DCD aBallballcollis     ; "BallBallCollision"
class chetoBallBallCollision : public chetoCollision {
public:
    chetoBallBallCollision();

    void reset();

public:
    chetoBkBallPtr mBallA; // 不持有对象，只保留引用
    chetoBkBallPtr mBallB; // 不持有对象，只保留引用
    double mInitialMomentum = 0.0;
};