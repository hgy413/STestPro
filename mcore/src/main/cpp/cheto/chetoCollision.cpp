#include "chetoCollision.h"

chetoBallBallCollision::chetoBallBallCollision()
        : chetoCollision(Collision_BallBall), mBallA(nullptr), mBallB(nullptr) {
}

chetoBallLineCollision::chetoBallLineCollision()
        : chetoCollision(Collision_BallLine), mBall(nullptr), mAngle(0.0) {
}

chetoBallPointCollision::chetoBallPointCollision()
        : chetoCollision(Collision_BallPoint), mBall(nullptr), mPoint{0.0, 0.0} {
}