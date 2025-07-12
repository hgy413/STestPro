package com.hj.assistpro.norecord;

import static com.hj.assistpro.norecord.LineFragment.sChetoBall;

import android.graphics.Canvas;
import android.graphics.Paint;
import android.graphics.PointF;
import android.util.Log;

/**
 * Soccer Stars 游戏辅助绘制类 - 集成专业反射计算算法
 *
 * ===== 更新说明 =====
 * • 安全检查升级：检查A球4个边缘点是否all inside polygon，如果任何outside则无效。
 * • 忽略dist计算，用pointInPolygon验证中心+边缘。
 * • 移除无效夹角。
 * • 边碰撞后直接延长线，不递归。
 * • 坐标系不变。
 */
public class DrawPro {
    private static final String TAG = "DrawPro";
    private static int mScreenWidth;
    private static int mScreenHeight;

    private static Paint mTableFramePaint;

    private static final int INITIAL_DEPTH = 12;
    private static boolean sIsSupportCollisionLine = false;

    private static final float EPSILON = 1e-3f;

    public static void onDraw(Canvas canvas, int screenWidth, int screenHeight, boolean isSupportCollisionLine) {
        if (mScreenWidth != screenWidth || mScreenHeight != screenHeight) {
            mScreenWidth = screenWidth;
            mScreenHeight = screenHeight;
        }
        sIsSupportCollisionLine = isSupportCollisionLine;
        onDrawTableFrame(canvas);
        onDrawSelectedBall(canvas);
    }

    public static void onDrawTableFrame(Canvas canvas) {
        if (sChetoBall != null && sChetoBall.mTableInfo != null && sChetoBall.mTableInfo.mTableShape != null && sChetoBall.mTableInfo.mTableShape.size() > 1) {
            for (int i = 0; i < sChetoBall.mTableInfo.mTableShape.size(); i++) {
                ChetoBall.chetoPoint currentPoint = sChetoBall.mTableInfo.mTableShape.get(i);
                ChetoBall.chetoPoint nextPoint;
                if (i == sChetoBall.mTableInfo.mTableShape.size() - 1) {
                    nextPoint = sChetoBall.mTableInfo.mTableShape.get(0);
                } else {
                    nextPoint = sChetoBall.mTableInfo.mTableShape.get(i + 1);
                }
                canvas.drawLine(
                        (float) currentPoint.x, (float) currentPoint.y,
                        (float) nextPoint.x, (float) nextPoint.y,
                        mTableFramePaint
                );
            }
        }
    }

    static {
        mTableFramePaint = new Paint();
        mTableFramePaint.setColor(android.graphics.Color.RED);
        mTableFramePaint.setStyle(Paint.Style.STROKE);
        mTableFramePaint.setStrokeWidth(1);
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
                    if (sChetoBall.mTableInfo.mFlipped) {
                        angle = Math.PI - angle;
                    }
                    simulateCollisions(canvas, i, x, y, (float) angle, INITIAL_DEPTH, sChetoBall.selBallPaint, -1);
                }
                break;
            }
        }
    }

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

    private static class CollisionInfo {
        PointF startPoint;
        PointF collisionPoint;
        float bDirectionAngle;
        int hitBallIndex;
        int sourceBallIndex;
        boolean isBorderCollision;
        int borderSide;

        CollisionInfo(int source, PointF start, PointF collision, float bAngle, int target, boolean isBorder) {
            sourceBallIndex = source;
            startPoint = start;
            collisionPoint = collision;
            bDirectionAngle = bAngle;
            hitBallIndex = target;
            isBorderCollision = isBorder;
            borderSide = -1;
        }

        CollisionInfo(int source, PointF start, PointF collision, float bAngle, int side) {
            sourceBallIndex = source;
            startPoint = start;
            collisionPoint = collision;
            bDirectionAngle = bAngle;
            hitBallIndex = source;
            isBorderCollision = true;
            borderSide = side;
        }
    }

    private static Vector2D angleToDirection(float angle) {
        float directionX = (float) Math.cos(angle);
        float directionY = (float) -Math.sin(angle);
        return new Vector2D(directionX, directionY);
    }

    public static float getRecommendedForceParameter(int currentDepth) {
        int collisionLevel = INITIAL_DEPTH - currentDepth + 1;

        float forceParameter;
        switch (collisionLevel) {
            case 1:
                forceParameter = 0.6f;
                break;
            case 2:
                forceParameter = 0.4f;
                break;
            case 3:
                forceParameter = 0.2f;
                break;
            default:
                forceParameter = Math.max(0.1f, 0.6f - (collisionLevel - 1) * 0.2f);
                break;
        }

        Log.d(TAG, String.format("Soccer Stars 力度计算：初始深度=%d，当前深度=%d，撞击层级=%d，力度参数=%.2f",
                INITIAL_DEPTH, currentDepth, collisionLevel, forceParameter));

        return forceParameter;
    }

    // pointInPolygon (ray casting)
    private static boolean pointInPolygon(float px, float py, java.util.Vector<ChetoBall.chetoPoint> polygon) {
        int n = polygon.size();
        boolean inside = false;
        for (int i = 0, j = n - 1; i < n; j = i++) {
            ChetoBall.chetoPoint a = polygon.get(i);
            ChetoBall.chetoPoint b = polygon.get(j);
            if ((a.y > py) != (b.y > py) && (px < a.x + (b.x - a.x) * (py - a.y) / (b.y - a.y + 1e-6))) {
                inside = !inside;
            }
        }
        Log.d(TAG, String.format("点(%.1f,%.1f) in polygon: %b", px, py, inside));
        return inside;
    }

    private static CollisionInfo findNextCollision(int currentBallIndex, float startX, float startY, float angle, int previousBallIndex, int currentDepth) {
        Vector2D start = new Vector2D(startX, startY);
        Vector2D direction = angleToDirection(angle);

        float minDistance = Float.MAX_VALUE;
        CollisionInfo nearestCollision = null;

        int collisionLevel = INITIAL_DEPTH - currentDepth + 1;

        Log.d(TAG, String.format("=== 碰撞检测开始 === 球%d, 前球%d, 角度%.1f°, 层级%d", currentBallIndex, previousBallIndex, Math.toDegrees(angle), collisionLevel));
        Log.d(TAG, String.format("方向向量: x=%.3f, y=%.3f (数学上正→Android上移y负)", direction.x, direction.y));

        float A_radius = (float) sChetoBall.mBalls[currentBallIndex].mRadius;
        Log.d(TAG, String.format("A球半径: %.1f", A_radius));

        // 球-球碰撞
        for (int i = 0; i < sChetoBall.mBallCount; i++) {
            if (i == currentBallIndex || i == previousBallIndex) continue;

            ChetoBall.chetoBall targetBall = sChetoBall.mBalls[i];
            if (targetBall.mPts.isEmpty()) continue;

            Vector2D target = new Vector2D((float) targetBall.mPts.get(0).x, (float) targetBall.mPts.get(0).y);
            float radiusSum = A_radius + (float) targetBall.mRadius;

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

                    Vector2D normal = target.subtract(collisionPoint).normalize();
                    float bDirectionAngle = (float) Math.atan2(-normal.y, normal.x);

                    boolean isValidCollision = true;

                    if (isValidCollision) {
                        boolean isPositionSafe = true;
                        if (sChetoBall.mTableInfo.mTableShape != null) {
                            java.util.Vector<ChetoBall.chetoPoint> shape = sChetoBall.mTableInfo.mTableShape;
                            // 检查中心
                            if (!pointInPolygon(collisionPoint.x, collisionPoint.y, shape)) {
                                isPositionSafe = false;
                                Log.d(TAG, String.format("无效位置: 球%d 中心 outside polygon", i));
                            } else {
                                // 检查4个边缘点
                                float[] edgesX = {collisionPoint.x - A_radius, collisionPoint.x + A_radius, collisionPoint.x, collisionPoint.x};
                                float[] edgesY = {collisionPoint.y, collisionPoint.y, collisionPoint.y - A_radius, collisionPoint.y + A_radius};
                                for (int k = 0; k < 4; k++) {
                                    if (!pointInPolygon(edgesX[k], edgesY[k], shape)) {
                                        isPositionSafe = false;
                                        Log.d(TAG, String.format("无效位置: 球%d 边缘点(%.1f,%.1f) outside polygon", i, edgesX[k], edgesY[k]));
                                        break;
                                    }
                                }
                            }
                        }

                        if (isPositionSafe && distance < minDistance) {
                            minDistance = distance;
                            nearestCollision = new CollisionInfo(
                                    currentBallIndex,
                                    new PointF(start.x, start.y),
                                    new PointF(collisionPoint.x, collisionPoint.y),
                                    bDirectionAngle,
                                    i,
                                    false
                            );
                            Log.d(TAG, String.format("有效球撞: 球%d, dist=%.1f, 角度%.1f°", i, minDistance, Math.toDegrees(bDirectionAngle)));
                        }
                    }
                }
            }
        }

        if (nearestCollision == null && sIsSupportCollisionLine && sChetoBall.mTableInfo.mTableShape != null) {
            java.util.Vector<ChetoBall.chetoPoint> shape = sChetoBall.mTableInfo.mTableShape;
            int numPoints = shape.size();
            if (numPoints < 3) return null;

            double area = 0;
            for (int i = 0; i < numPoints; i++) {
                ChetoBall.chetoPoint p1 = shape.get(i);
                ChetoBall.chetoPoint p2 = shape.get((i + 1) % numPoints);
                area += p1.x * p2.y - p2.x * p1.y;
            }
            boolean isCCW = area > 0;

            for (int i = 0; i < numPoints; i++) {
                ChetoBall.chetoPoint p1 = shape.get(i);
                ChetoBall.chetoPoint p2 = shape.get((i + 1) % numPoints);

                double dx = p2.x - p1.x;
                double dy = p2.y - p1.y;
                double len = Math.sqrt(dx * dx + dy * dy);
                if (len == 0) continue;

                double nx = dy / len;
                double ny = -dx / len;
                if (!isCCW) {
                    nx = -nx;
                    ny = -ny;
                }

                double n_p1 = nx * p1.x + ny * p1.y;
                double np = n_p1 - A_radius;

                double ns = nx * startX + ny * startY;
                double nd = nx * direction.x + ny * direction.y;
                if (Math.abs(nd) < 1e-6) continue;

                double t = (np - ns) / nd;
                if (t <= 1e-6) continue;

                double ix = startX + t * direction.x;
                double iy = startY + t * direction.y;

                double s = ((ix - p1.x) * dx + (iy - p1.y) * dy) / (dx * dx + dy * dy);
                if (s < 0 || s > 1) continue;

                float distance = (float) t;
                if (distance < minDistance) {
                    minDistance = distance;

                    boolean isVertical = Math.abs(dx) < Math.abs(dy);
                    SoccerStarsReflection.ReflectionType reflectionType = isVertical ? SoccerStarsReflection.ReflectionType.VERTICAL : SoccerStarsReflection.ReflectionType.HORIZONTAL;

                    float incomingAngleDegrees = (float) Math.toDegrees(angle);
                    incomingAngleDegrees = SoccerStarsReflection.normalizeAngle(incomingAngleDegrees);

                    float forceParameter = getRecommendedForceParameter(currentDepth);

                    float reflectedAngleDegrees = SoccerStarsReflection.calculateSoccerStarsReflection(incomingAngleDegrees, reflectionType, forceParameter);

                    float reflectedAngle = (float) Math.toRadians(reflectedAngleDegrees);

                    nearestCollision = new CollisionInfo(
                            currentBallIndex,
                            new PointF(startX, startY),
                            new PointF((float) ix, (float) iy),
                            reflectedAngle,
                            i
                    );
                    Log.d(TAG, String.format("有效边撞: 边%d, 类型%s, 入射%.1f°, 反射%.1f°, dist=%.1f", i, reflectionType.name(), incomingAngleDegrees, reflectedAngleDegrees, minDistance));
                }
            }
        }

        if (nearestCollision == null) {
            Log.d(TAG, "无有效碰撞，只画直线");
        }
        return nearestCollision;
    }

    public static void simulateCollisions(Canvas canvas, int currentBallIndex, float startX, float startY, float angle, int depth, Paint linePaint, int previousBallIndex) {
        if (depth <= 0) return;

        CollisionInfo collision = findNextCollision(currentBallIndex, startX, startY, angle, previousBallIndex, depth);
        if (collision != null) {
            canvas.drawLine(collision.startPoint.x, collision.startPoint.y, collision.collisionPoint.x, collision.collisionPoint.y, linePaint);

            float radius = (float) sChetoBall.mBalls[collision.sourceBallIndex].mRadius;
            canvas.drawCircle(collision.collisionPoint.x, collision.collisionPoint.y, radius, linePaint);

            if (collision.isBorderCollision) {
                float lineLength = 2000f;
                Vector2D direction = angleToDirection(collision.bDirectionAngle);
                float endX = collision.collisionPoint.x + direction.x * lineLength;
                float endY = collision.collisionPoint.y + direction.y * lineLength;
                canvas.drawLine(collision.collisionPoint.x, collision.collisionPoint.y, endX, endY, linePaint);
            } else {
                CollisionInfo nextCollision = null;
                if (depth > 1) {
                    nextCollision = findNextCollision(collision.hitBallIndex, collision.collisionPoint.x, collision.collisionPoint.y, collision.bDirectionAngle, collision.sourceBallIndex, depth - 1);
                }
                if (nextCollision != null) {
                    canvas.drawLine(collision.collisionPoint.x, collision.collisionPoint.y, nextCollision.collisionPoint.x, nextCollision.collisionPoint.y, linePaint);
                } else {
                    float lineLength = 2000f;
                    Vector2D direction = angleToDirection(collision.bDirectionAngle);
                    float endX = collision.collisionPoint.x + direction.x * lineLength;
                    float endY = collision.collisionPoint.y + direction.y * lineLength;
                    canvas.drawLine(collision.collisionPoint.x, collision.collisionPoint.y, endX, endY, linePaint);
                }

                simulateCollisions(canvas, collision.hitBallIndex, collision.collisionPoint.x, collision.collisionPoint.y, collision.bDirectionAngle, depth - 1, linePaint, collision.sourceBallIndex);
            }
        } else {
            float lineLength = 2000f;
            Vector2D direction = angleToDirection(angle);
            float endX = startX + direction.x * lineLength;
            float endY = startY + direction.y * lineLength;
            canvas.drawLine(startX, startY, endX, endY, linePaint);
        }
    }
}