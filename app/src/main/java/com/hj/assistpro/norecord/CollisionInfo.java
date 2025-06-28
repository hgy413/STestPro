package com.hj.assistpro.norecord;

import android.graphics.PointF;

public class CollisionInfo {
    PointF startPoint;     // 起始点
    PointF collisionPoint; // 碰撞点
    float collisionAngle;  // 入射角度
    float reflectionAngle; // 反射角度
    int hitBallIndex;      // 被击中球的索引
    int sourceBallIndex;   // 发起碰撞的球索引

    CollisionInfo(int source, PointF start, PointF collision, float inAngle, float outAngle, int target) {
        sourceBallIndex = source;
        startPoint = start;
        collisionPoint = collision;
        collisionAngle = inAngle;
        reflectionAngle = outAngle;
        hitBallIndex = target;
    }
}
