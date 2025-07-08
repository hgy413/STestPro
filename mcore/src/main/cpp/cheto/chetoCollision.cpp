#include "chetoCollision.h"

chetoCollision::chetoCollision() {
    reset();
}

void chetoCollision::reset() {
    mType = Collision_NULL;
    mTime = 0.0;
    mForce = 0.0;
}

chetoBallBallCollision::chetoBallBallCollision() {
    reset();
}

void chetoBallBallCollision::reset() {
    // 先调用基类的reset()
    chetoCollision::reset();

    //
    mBallA = 0;
    mBallB = 0;
    mInitialMomentum = 0.0;
}