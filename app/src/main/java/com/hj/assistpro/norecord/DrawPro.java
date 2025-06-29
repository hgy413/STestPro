package com.hj.assistpro.norecord;

import static com.hj.assistpro.norecord.LineFragment.sChetoBall;

import android.graphics.Canvas;
import android.graphics.Paint;
import android.graphics.PointF;
import android.graphics.RectF;
import android.util.Log;

public class DrawPro {
    private static final String TAG = "DrawPro";
    private static int mScreenWidth;
    private static int mScreenHeight;

    // 添加估算边框的静态变量
    private static RectF sTableFrameRect;
    private static Paint mTableFramePaint;

    public static void onDraw(Canvas canvas, int screenWidth, int screenHeight) {
        // 当尺寸变化时才重新计算
        if (mScreenWidth != screenWidth || mScreenHeight != screenHeight) {
            mScreenWidth = screenWidth;
            mScreenHeight = screenHeight;
            initTableFrame(screenWidth, screenHeight);
        }
        onDrawTableFrame(canvas);
        onDrawSelectedBall(canvas);
    }

    public static void onDrawTableFrame(Canvas canvas) {
        if (sTableFrameRect == null) {
            initTableFrame(mScreenWidth, mScreenHeight);
        }
        // 绘制台球桌边框
        canvas.drawRect(sTableFrameRect, mTableFramePaint);
    }

    // 封装初始化tableFrame的函数
    private static void initTableFrame(int screenWidth, int screenHeight) {
        // 计算比例
        float leftRatio = 390f / 2282f;   // ≈ 0.174
        float rightRatio = 390f / 2282f;  // ≈ 0.175
        float topRatio = 182f / 1080f;    // ≈ 0.169
        float bottomRatio = 32f / 1080f;  // ≈ 0.030

        // 根据当前屏幕尺寸计算实际边框位置
        float leftBorder = screenWidth * leftRatio;
        float rightBorder = screenWidth - (screenWidth * rightRatio);
        float topBorder = screenHeight * topRatio;
        float bottomBorder = screenHeight - (screenHeight * bottomRatio);

        if (sTableFrameRect == null) {
            sTableFrameRect = new RectF(leftBorder, topBorder, rightBorder, bottomBorder);
        } else {
            sTableFrameRect.set(leftBorder, topBorder, rightBorder, bottomBorder);
        }

        // 初始化画笔
        if (mTableFramePaint == null) {
            mTableFramePaint = new Paint();
            mTableFramePaint.setColor(android.graphics.Color.RED);
            mTableFramePaint.setStyle(Paint.Style.STROKE);
            mTableFramePaint.setStrokeWidth(1);
        }
    }

    public static void onDrawSelectedBall(Canvas canvas) {
        for (int i = 0; i < sChetoBall.mBallCount; i++) {
            ChetoBall.chetoBall ball = sChetoBall.mBalls[i];
            if (ball.mIsSelected && ball.mPts.size() >= 1) {
                float x = (float) ball.mPts.get(0).x;
                float y = (float) ball.mPts.get(0).y;
                canvas.drawCircle(x, y, (float) ball.mRadius, sChetoBall.selBallPaint);

                if (sChetoBall.mTableInfo.mAngle != 0) {
                    double angle = sChetoBall.mTableInfo.mAngle;
                    if (0 != sChetoBall.mTableInfo.mFlipped) {
                        angle = Math.PI - angle; // 如果翻转了，角度取反
                    }
                    // 模拟碰撞，初始 previousBallIndex 为 -1
                    simulateCollisions(canvas, i, x, y, (float) angle, 12, sChetoBall.selBallPaint, -1);
                }
                break;
            }
        }
    }

    // 向量类，用于简化计算
    private static class Vector2D {
        float x, y;
        Vector2D(float x, float y) {
            this.x = x;
            this.y = y;
        }
        Vector2D subtract(Vector2D other) {
            return new Vector2D(this.x - other.x, this.y - other.y);
        }
        float dot(Vector2D other) {
            return this.x * other.x + this.y * other.y;
        }
        Vector2D normalize() {
            float length = (float) Math.sqrt(x * x + y * y);
            return length == 0 ? new Vector2D(0, 0) : new Vector2D(x / length, y / length);
        }
        Vector2D multiply(float scalar) {
            return new Vector2D(x * scalar, y * scalar);
        }
    }

    // 碰撞信息结构体
    private static class CollisionInfo {
        PointF startPoint;     // 起始点
        PointF collisionPoint; // 碰撞点
        float bDirectionAngle; // B球前进方向角度
        int hitBallIndex;      // 被击中球的索引
        int sourceBallIndex;   // 发起碰撞的球索引

        CollisionInfo(int source, PointF start, PointF collision, float bAngle, int target) {
            sourceBallIndex = source;
            startPoint = start;
            collisionPoint = collision;
            bDirectionAngle = bAngle;
            hitBallIndex = target;
        }
    }

    // 将数学坐标系角度转换为 Android 坐标系方向向量
    private static Vector2D angleToDirection(float angle) {
        float directionX = (float) Math.cos(angle);   // x 分量：右为正
        float directionY = (float) -Math.sin(angle);  // y 分量：转换为向下为正
        return new Vector2D(directionX, directionY);
    }

    // 寻找下一次碰撞，跳过当前球和前一个球
    private static CollisionInfo findNextCollision(int currentBallIndex, float startX, float startY, float angle, int previousBallIndex) {
        Vector2D start = new Vector2D(startX, startY);
        Vector2D direction = angleToDirection(angle);

        float minDistance = Float.MAX_VALUE;
        CollisionInfo nearestCollision = null;

        Log.d(TAG, "查找球" + currentBallIndex + "的下一个碰撞，前一个球=" + previousBallIndex + "，角度=" + Math.toDegrees(angle));

        for (int i = 0; i < sChetoBall.mBallCount; i++) {
            if (i == currentBallIndex || i == previousBallIndex) continue;

            ChetoBall.chetoBall targetBall = sChetoBall.mBalls[i];
            if (targetBall.mPts.isEmpty()) continue; // 跳过没有位置的球

            Vector2D target = new Vector2D((float) targetBall.mPts.get(0).x, (float) targetBall.mPts.get(0).y);
            float radiusSum = (float) (sChetoBall.mBalls[currentBallIndex].mRadius + targetBall.mRadius);

            // 射线与球的碰撞检测
            Vector2D oc = start.subtract(target);
            float a = direction.dot(direction);
            float b = 2 * oc.dot(direction);
            float c = oc.dot(oc) - radiusSum * radiusSum;
            float discriminant = b * b - 4 * a * c;

            if (discriminant > 0) {
                float sqrtD = (float) Math.sqrt(discriminant);
                float t1 = (-b - sqrtD) / (2 * a);
                float t2 = (-b + sqrtD) / (2 * a);
                float t = (t1 > 0) ? t1 : (t2 > 0 ? t2 : -1);
                if (t > 0) {
                    Vector2D collisionPoint = new Vector2D(start.x + t * direction.x, start.y + t * direction.y);
                    float distance = (float) Math.sqrt(Math.pow(collisionPoint.x - start.x, 2) + Math.pow(collisionPoint.y - start.y, 2));
                    if (distance < minDistance) {
                        // 计算碰撞方向
                        Vector2D normal = target.subtract(collisionPoint).normalize();
                        float bDirectionAngle = (float) Math.atan2(-normal.y, normal.x);

                        // 验证方向是否合理
                        boolean isValidCollision = true;

                        if (previousBallIndex >= 0) {
                            // 获取前一个球的位置
                            Vector2D prevBall = new Vector2D(
                                    (float) sChetoBall.mBalls[previousBallIndex].mPts.get(0).x,
                                    (float) sChetoBall.mBalls[previousBallIndex].mPts.get(0).y);

                            // A到B的向量（修正方向）
                            Vector2D AtoB = prevBall.subtract(start).normalize();
                            // B到C的向量
                            Vector2D BtoC = target.subtract(start).normalize();

                            // 计算夹角的余弦值
                            float cosAngle = AtoB.dot(BtoC);

                            // 如果余弦值大于0，夹角小于90度，不符合物理规律
                            if (cosAngle > 0) {
                                isValidCollision = false;
                                Log.d(TAG, "无效碰撞：球" + i + "，A→B与B→C夹角小于90度，cos值=" + cosAngle);
                            }
                        }

                        if (isValidCollision) {
                            minDistance = distance;
                            nearestCollision = new CollisionInfo(
                                    currentBallIndex,
                                    new PointF(start.x, start.y),
                                    new PointF(collisionPoint.x, collisionPoint.y),
                                    bDirectionAngle,
                                    i
                            );
                            Log.d(TAG, "找到有效碰撞：球" + i + "，距离=" + distance + "，角度=" +
                                    Math.toDegrees(bDirectionAngle) + "，碰撞点=(" +
                                    collisionPoint.x + "," + collisionPoint.y + ")");
                        }
                    }
                }
            }
        }

        if (nearestCollision != null) {
            Log.d(TAG, "最终选定碰撞：球" + nearestCollision.hitBallIndex +
                    "，距离=" + minDistance + "，角度=" + Math.toDegrees(nearestCollision.bDirectionAngle));
        } else {
            Log.d(TAG, "球" + currentBallIndex + "没有找到有效碰撞");
        }

        return nearestCollision;
    }

    // 模拟多次碰撞并绘制
    public static void simulateCollisions(Canvas canvas, int currentBallIndex, float startX, float startY, float angle, int depth, Paint linePaint, int previousBallIndex) {
        if (depth <= 0) return;

        CollisionInfo collision = findNextCollision(currentBallIndex, startX, startY, angle, previousBallIndex);
        if (collision != null) {
            // 绘制A球到碰撞点的线路
            canvas.drawLine(collision.startPoint.x, collision.startPoint.y, collision.collisionPoint.x, collision.collisionPoint.y, linePaint);

            // 在碰撞点绘制A球的圆圈
            float radius = (float) sChetoBall.mBalls[collision.sourceBallIndex].mRadius;
            canvas.drawCircle(collision.collisionPoint.x, collision.collisionPoint.y, radius, linePaint);

            // 检查B球是否会与下一个球碰撞
            CollisionInfo nextCollision = null;
            if (depth > 1) {
                // 如果深度大于1，继续寻找B球的碰撞
                nextCollision = findNextCollision(collision.hitBallIndex, collision.collisionPoint.x, collision.collisionPoint.y, collision.bDirectionAngle, collision.sourceBallIndex);
            }
            if (nextCollision != null) {
                // 如果B球会碰撞到C球，绘制B球到C球碰撞点的线路
                canvas.drawLine(collision.collisionPoint.x, collision.collisionPoint.y, nextCollision.collisionPoint.x, nextCollision.collisionPoint.y, linePaint);
            } else {
                // 如果B球没有碰撞，绘制1000单位的延长线
                float lineLength = 2000f;
                Vector2D direction = angleToDirection(collision.bDirectionAngle);
                float endX = collision.collisionPoint.x + direction.x * lineLength;
                float endY = collision.collisionPoint.y + direction.y * lineLength;
                canvas.drawLine(collision.collisionPoint.x, collision.collisionPoint.y, endX, endY, linePaint);
            }

            // 递归模拟B球的后续碰撞
            simulateCollisions(canvas, collision.hitBallIndex, collision.collisionPoint.x, collision.collisionPoint.y, collision.bDirectionAngle, depth - 1, linePaint, collision.sourceBallIndex);
        } else {
            float lineLength = 2000f;
            Vector2D direction = angleToDirection(angle);
            float endX = startX + direction.x * lineLength;
            float endY = startY + direction.y * lineLength;
            canvas.drawLine(startX, startY, endX, endY, linePaint);
        }
    }
}
