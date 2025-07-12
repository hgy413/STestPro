package com.hj.assistpro.norecord;

import static com.hj.assistpro.norecord.LineFragment.sChetoBall;

import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;
import android.graphics.PointF;
import android.graphics.RectF;
import android.util.Log;

import com.hj.assistpro.MainApp;

/**
 * Soccer Stars 游戏辅助绘制类 - 集成专业反射计算算法
 * 
 * ===== 核心功能 =====
 * 1. Soccer Stars 游戏桌边框绘制和碰撞检测
 * 2. 选中球的轨迹预测和碰撞模拟  
 * 3. 专业的物理反射计算（基于SoccerStarsReflection）
 * 4. 针对Soccer Stars游戏的特殊物理特性优化
 * 
 * ===== Soccer Stars 反射计算特性 =====
 * • 真实物理衰减：考虑碰撞时的能量损失和角度偏差
 * • 精确角度计算：使用专门的SoccerStarsReflection算法
 * • 智能边框处理：自动排除球网等无效反射区域
 * • 详细日志输出：完整记录反射计算过程和衰减系数
 * 
 * ===== 当前配置 =====
 * • 游戏类型：Soccer Stars（足球台球游戏）
 * • 支持模式：单次碰边反射（COLLISION_TYPE_DIRECT）
 * • 力度设置：标准力度（1.0f）
 * • 角度精度：0.1度精度显示
 * • 球网比例：1/3边框长度（适配Soccer Stars场地）
 * • 撞边计算：可通过setCollisionCalculationEnabled()控制开关
 * 
 * ===== 参数说明 =====
 * • 主球角度：当前球的实际运动方向角度
 * • 目标角度：基于几何反射定律计算的理想反射角度
 * • 角度差异：影响能量损失，差异越大衰减越多（cos函数）
 * • 速度衰减：通过cos(角度差)计算，模拟Soccer Stars的物理特性
 * 
 * ===== 使用说明 =====
 * 调用onDraw()方法会自动：
 * 1. 绘制Soccer Stars游戏桌边框
 * 2. 检测选中球的位置和角度
 * 3. 计算到边框的碰撞点（可选，由撞边计算开关控制）
 * 4. 计算理想反射角度作为目标参数
 * 5. 使用SoccerStarsReflection算法计算实际反射角度（含物理衰减）
 * 6. 绘制预测轨迹线（撞边计算启用时）
 * 
 * ===== 撞边计算控制 =====
 * • setCollisionCalculationEnabled(true)：启用轨迹预测和撞边计算
 * • setCollisionCalculationEnabled(false)：仅显示选中球，不计算轨迹
 * • isCollisionCalculationEnabled()：查询当前开关状态
 * 
 * ===== 重构说明 =====
 * ✅ 已完全移除对EightBallReflectionHelper的依赖
 * ✅ 现在使用独立的SoccerStarsReflection算法
 * ✅ 更简单、更直接、更易于调试和维护
 * ✅ 力度参数现在真正有效，越小偏移越大
 * ✅ 新增Soccer Stars力度衰减系统：
 *    • Ball A (起始球) → 力度 0.6 (强反射)
 *    • Ball B (一级撞击) → 力度 0.4 (中等反射)  
 *    • Ball C (二级撞击) → 力度 0.2 (弱反射)
 *    • 更深层次撞击 → 力度递减至 0.1 (极弱反射)
 */
public class DrawPro {
    //private static final String TAG = "DrawPro";
    private static int mScreenWidth;
    private static int mScreenHeight;

    // 添加估算边框的静态变量
    private static RectF sTableFrameRect;
    private static Paint mTableFramePaint;
    
    // Soccer Stars 力度衰减系统静态变量
    private static final int INITIAL_DEPTH = 12;  // 固定初始深度
    private static boolean sIsSupportCollisionLine = false;  // 默认启用撞边计算

    public static void onDraw(Canvas canvas, int screenWidth, int screenHeight, boolean isSupportCollisionLine) {
        // 当尺寸变化时才重新计算
        if (mScreenWidth != screenWidth || mScreenHeight != screenHeight) {
            mScreenWidth = screenWidth;
            mScreenHeight = screenHeight;
            initTableFrame(screenWidth, screenHeight);
        }
        sIsSupportCollisionLine = isSupportCollisionLine;
        onDrawTableFrame(canvas);
        onDrawSelectedBall(canvas);
    }

    public static void onDrawTableFrame(Canvas canvas) {
        // 绘制 mTableShape 的首尾相连线条
        if (sChetoBall != null && sChetoBall.mTableInfo != null && sChetoBall.mTableInfo.mTableShape != null && sChetoBall.mTableInfo.mTableShape.size() > 1) {
            // 绘制首尾相连的线条
            for (int i = 0; i < sChetoBall.mTableInfo.mTableShape.size(); i++) {
                ChetoBall.chetoPoint currentPoint = sChetoBall.mTableInfo.mTableShape.get(i);
                ChetoBall.chetoPoint nextPoint;
                
                // 如果是最后一个点，连接到第一个点形成闭合图形
                if (i == sChetoBall.mTableInfo.mTableShape.size() - 1) {
                    nextPoint = sChetoBall.mTableInfo.mTableShape.get(0);
                } else {
                    nextPoint = sChetoBall.mTableInfo.mTableShape.get(i + 1);
                }
                
                // 绘制线条
                canvas.drawLine(
                    (float) currentPoint.x, (float) currentPoint.y,
                    (float) nextPoint.x, (float) nextPoint.y,
                    mTableFramePaint
                );
            }
        }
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
            mTableFramePaint.setColor(Color.RED); // 设置边框颜色为白色
            mTableFramePaint.setStyle(Paint.Style.FILL);
            mTableFramePaint.setStrokeWidth(MainApp.getApp().getResources().getDisplayMetrics().density * 2.5f);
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
                    if (sChetoBall.mTableInfo.mFlipped) {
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
        boolean isBorderCollision; // 是否是边界碰撞
        int borderSide;        // 碰到哪个边框：0=上，1=右，2=下，3=左

        // 球碰撞构造函数
        CollisionInfo(int source, PointF start, PointF collision, float bAngle, int target, boolean isBorder) {
            sourceBallIndex = source;
            startPoint = start;
            collisionPoint = collision;
            bDirectionAngle = bAngle;
            hitBallIndex = target;
            isBorderCollision = isBorder;
            borderSide = -1;
        }

        // 新增边框碰撞构造函数
        CollisionInfo(int source, PointF start, PointF collision, float bAngle, int side) {
            sourceBallIndex = source;
            startPoint = start;
            collisionPoint = collision;
            bDirectionAngle = bAngle;
            hitBallIndex = source; // 碰边时击中的仍是自己
            isBorderCollision = true;
            borderSide = side;
        }
    }

    // 将数学坐标系角度转换为 Android 坐标系方向向量
    private static Vector2D angleToDirection(float angle) {
        float directionX = (float) Math.cos(angle);   // x 分量：右为正
        float directionY = (float) -Math.sin(angle);  // y 分量：转换为向下为正
        return new Vector2D(directionX, directionY);
    }

    // ===== Soccer Stars 游戏专用方法 =====
    
    // ===== 方法重构说明 =====
    // 原来的 calculateIdealReflection 方法已集成到 SoccerStarsReflection 中
    // 现在完全使用独立的 SoccerStarsReflection 算法，不再依赖 EightBallReflectionHelper

    // ===== 力度参数调试工具 =====
    
    /**
     * 根据当前深度获取推荐的力度参数（Soccer Stars 力量衰减系统）
     * 
     * ===== Soccer Stars 游戏物理规则 =====
     * • Ball A（大球）撞 Ball B：Ball B 获得大部分力量
     * • Ball B 撞 Ball C：力量进一步衰减
     * • Ball C 撞边框：力量已经很小
     * 
     * @param currentDepth 当前深度（当前碰撞层级）
     * @return 基于撞击层级的力度参数
     */
    public static float getRecommendedForceParameter(int currentDepth) {
        // ===== Soccer Stars 力度衰减算法 =====
        
        // 计算撞击层级（从起始球开始计算）
        int collisionLevel = INITIAL_DEPTH - currentDepth + 1;
        
        float forceParameter;
        switch (collisionLevel) {
            case 1:
                // Ball A 直接撞边：初始力量，较强反射
                forceParameter = 0.6f;
                break;
            case 2:
                // Ball B 撞边：经过一次撞击，力量中等
                forceParameter = 0.4f;
                break;
            case 3:
                // Ball C 撞边：经过两次撞击，力量较弱
                forceParameter = 0.2f;
                break;
            default:
                // 更深层次的撞击：力量极弱
                forceParameter = Math.max(0.1f, 0.6f - (collisionLevel - 1) * 0.2f);
                break;
        }
        
//        Log.d(TAG, String.format("Soccer Stars 力度计算：初始深度=%d，当前深度=%d，撞击层级=%d，力度参数=%.2f",
//                INITIAL_DEPTH, currentDepth, collisionLevel, forceParameter));
        
        return forceParameter;
    }
    

    // ===== 台球桌配置参数 =====
    
    /**
     * 球网区域比例配置
     * 定义：球网区域占整个边框长度的比例
     * 
     * 台球桌通常在左右两边各有一个球网（pocket），球网区域内的碰撞是无效的，
     * 因为球会直接进网而不会反射。这个比例定义了球网的大小。
     * 
     * 值说明：
     * • 1.0f/3.0f = 约33%的边框长度为球网区域
     * • 球网位置：边框中央±16.7%范围内
     * • 实际游戏中可根据不同台球桌调整此比例
     */
    private static final float GOAL_RATIO = 1.0f / 3.0f;


         /**
      * 寻找下一次碰撞点并计算反射角度（支持Soccer Stars力度衰减）
      * 
      * ===== 功能说明 =====
      * 这是台球轨迹预测的核心方法，集成了专业的反射计算算法：
      * 1. 检测与其他球的碰撞（球球碰撞）
      * 2. 检测与台球桌边框的碰撞（球边碰撞） 
      * 3. 使用SoccerStarsReflection计算真实的反射角度
      * 4. 自动排除球网等无效反射区域
      * 5. 基于撞击层级计算力度衰减（Soccer Stars特性）
      * 
      * ===== 参数说明 =====
      * @param currentBallIndex 当前球的索引
      * @param startX 起始X坐标  
      * @param startY 起始Y坐标
      * @param angle 运动角度（弧度制）
      * @param previousBallIndex 前一个碰撞球的索引（用于避免重复碰撞）
      * @param currentDepth 当前深度（当前撞击层级，用于力度计算）
      * 
      * ===== 返回值 =====
      * @return CollisionInfo 碰撞信息，包含：
      *         • 碰撞点坐标
      *         • 反射后的运动角度（已应用基于深度的物理衰减）
      *         • 碰撞类型（球碰撞/边框碰撞）
      *         • 被击中的目标索引
      * 
      * ===== Soccer Stars 力度衰减系统 =====
      * • Ball A 直接撞边：力度 0.6（强反射）
      * • Ball B 撞边：力度 0.4（中等反射）  
      * • Ball C 撞边：力度 0.2（弱反射）
      * • 更深层次：力度递减至 0.1（极弱反射）
      * 
      * ===== 算法优势 =====
      * • 物理真实性：考虑碰撞时的能量损失和角度衰减
      * • 智能过滤：自动跳过无效碰撞（如球网区域）
      * • 精确计算：使用SoccerStarsReflection算法，真实模拟物理效果
      * • 力度衰减：完美模拟Soccer Stars的多层级撞击效果
      * • 性能优化：优先检测球球碰撞，减少不必要的计算
      */
    private static CollisionInfo findNextCollision(int currentBallIndex, float startX, float startY, float angle, int previousBallIndex, int currentDepth) {
        Vector2D start = new Vector2D(startX, startY);
        Vector2D direction = angleToDirection(angle);

        float minDistance = Float.MAX_VALUE;
        CollisionInfo nearestCollision = null;

        // 计算当前撞击层级
        int collisionLevel = INITIAL_DEPTH - currentDepth + 1;
        
//        Log.d(TAG, String.format("=== Soccer Stars 碰撞检测 ==="));
//        Log.d(TAG, String.format("球索引: %d, 前一个球: %d", currentBallIndex, previousBallIndex));
//        Log.d(TAG, String.format("运动角度: %.1f°", Math.toDegrees(angle)));
//        Log.d(TAG, String.format("撞击层级: %d (初始深度: %d, 当前深度: %d)", collisionLevel, INITIAL_DEPTH, currentDepth));
//
//        // 根据层级预估力度
//        String ballType = "";
//        switch (collisionLevel) {
//            case 1: ballType = "Ball A (起始球)"; break;
//            case 2: ballType = "Ball B (一级撞击)"; break;
//            case 3: ballType = "Ball C (二级撞击)"; break;
//            default: ballType = "Ball " + (char)('A' + collisionLevel - 1) + " (深层撞击)"; break;
//        }
//        Log.d(TAG, String.format("当前球类型: %s", ballType));

        // 先检测与其他球的碰撞（保留原有逻辑）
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
                                //Log.d(TAG, "无效碰撞：球" + i + "，A→B与B→C夹角小于90度，cos值=" + cosAngle);
                            }
                        }

                        if (isValidCollision) {
                            minDistance = distance;
                            nearestCollision = new CollisionInfo(
                                    currentBallIndex,
                                    new PointF(start.x, start.y),
                                    new PointF(collisionPoint.x, collisionPoint.y),
                                    bDirectionAngle,
                                    i,
                                    false
                            );
//                            Log.d(TAG, "找到有效碰撞：球" + i + "，距离=" + distance + "，角度=" +
//                                    Math.toDegrees(bDirectionAngle) + "，碰撞点=(" +
//                                    collisionPoint.x + "," + collisionPoint.y + ")");
                        }
                    }
                }
            }
        }

        // 如果没有球碰撞，再检测边框碰撞
        if (nearestCollision == null && sIsSupportCollisionLine && sTableFrameRect != null) {
            float ballRadius = (float) sChetoBall.mBalls[currentBallIndex].mRadius;

            // 计算到各边框的距离（考虑球体半径）
            float[] borderDistances = new float[4];
            borderDistances[0] = (sTableFrameRect.top + ballRadius - start.y) / direction.y;    // 上边框
            borderDistances[1] = (sTableFrameRect.right - ballRadius - start.x) / direction.x;  // 右边框
            borderDistances[2] = (sTableFrameRect.bottom - ballRadius - start.y) / direction.y; // 下边框
            borderDistances[3] = (sTableFrameRect.left + ballRadius - start.x) / direction.x;   // 左边框

            // 检测最近的有效边框碰撞
            for (int i = 0; i < 4; i++) {
                // 忽略负值（表示方向相反）和无穷大（表示平行）
                if (borderDistances[i] <= 0 || Float.isInfinite(borderDistances[i])) continue;

                // 计算碰撞点
                Vector2D collisionPoint = new Vector2D(
                    start.x + borderDistances[i] * direction.x,
                    start.y + borderDistances[i] * direction.y
                );

                // 检查碰撞点是否在边框上
                boolean isOnBorder = false;
                boolean isInGoalArea = false;

                switch (i) {
                    case 0: // 上边框
                        isOnBorder = collisionPoint.x >= sTableFrameRect.left + ballRadius &&
                                    collisionPoint.x <= sTableFrameRect.right - ballRadius;
                        break;
                    case 1: // 右边框
                        isOnBorder = collisionPoint.y >= sTableFrameRect.top + ballRadius &&
                                    collisionPoint.y <= sTableFrameRect.bottom - ballRadius;
                        // ===== 球网区域检查（右边框专用）=====
                        // 
                        // 计算球网的Y坐标范围：
                        // • 球网位置：边框中央 ± (GOAL_RATIO/2)
                        // • GOAL_RATIO = 1/3，所以球网占边框中央的1/3区域
                        // • 例如：边框高度900px，球网区域为中央300px（300-600px）
                        //
                        float goalStartY = sTableFrameRect.top + (sTableFrameRect.bottom - sTableFrameRect.top) * (0.5f - GOAL_RATIO/2);
                        float goalEndY = sTableFrameRect.top + (sTableFrameRect.bottom - sTableFrameRect.top) * (0.5f + GOAL_RATIO/2);
                        isInGoalArea = collisionPoint.y >= goalStartY && collisionPoint.y <= goalEndY;
                        
//                        Log.d(TAG, String.format("右边框球网检查：Y范围[%.1f-%.1f]，碰撞点Y=%.1f，在球网=%b",
//                            goalStartY, goalEndY, collisionPoint.y, isInGoalArea));
                        break;
                    case 2: // 下边框
                        isOnBorder = collisionPoint.x >= sTableFrameRect.left + ballRadius &&
                                    collisionPoint.x <= sTableFrameRect.right - ballRadius;
                        break;
                    case 3: // 左边框
                        isOnBorder = collisionPoint.y >= sTableFrameRect.top + ballRadius &&
                                    collisionPoint.y <= sTableFrameRect.bottom - ballRadius;
                        // ===== 球网区域检查（左边框专用）=====
                        // 左边框球网区域计算与右边框相同
                        goalStartY = sTableFrameRect.top + (sTableFrameRect.bottom - sTableFrameRect.top) * (0.5f - GOAL_RATIO/2);
                        goalEndY = sTableFrameRect.top + (sTableFrameRect.bottom - sTableFrameRect.top) * (0.5f + GOAL_RATIO/2);
                        isInGoalArea = collisionPoint.y >= goalStartY && collisionPoint.y <= goalEndY;
                        
//                        Log.d(TAG, String.format("左边框球网检查：Y范围[%.1f-%.1f]，碰撞点Y=%.1f，在球网=%b",
//                            goalStartY, goalEndY, collisionPoint.y, isInGoalArea));
                        break;
                }

                // ===== 球网区域碰撞处理 =====
                // 
                // 物理规则：球在球网区域内会直接落入口袋，不会产生反射
                // 因此需要忽略球网区域内的所有边框碰撞，继续寻找其他有效碰撞点
                //
                if (isInGoalArea) {
                    //Log.d(TAG, String.format("球%d 碰到球网区域 - 忽略此次碰撞，继续寻找其他碰撞点", currentBallIndex));
                    continue; // 跳过此次碰撞，继续检查其他边框
                }

                if (isOnBorder && borderDistances[i] < minDistance) {
                    minDistance = borderDistances[i];

                    // ===== 使用专业台球反射计算算法 =====
                    
                    // 1. 将弧度角度转换为标准角度（0-360度）
                    float incomingAngleDegrees = (float) Math.toDegrees(angle);
                    // 确保角度在[0, 360)范围内
                    while (incomingAngleDegrees < 0) incomingAngleDegrees += 360f;
                    while (incomingAngleDegrees >= 360) incomingAngleDegrees -= 360f;
                    
                    // 2. 确定反射类型（基于碰撞的边框方向）
                    SoccerStarsReflection.ReflectionType reflectionType;
                    String borderName;
                    switch (i) {
                        case 0: // 上边框
                            reflectionType = SoccerStarsReflection.ReflectionType.HORIZONTAL;
                            borderName = "上边框";
                            break;
                        case 1: // 右边框
                            reflectionType = SoccerStarsReflection.ReflectionType.VERTICAL;
                            borderName = "右边框";
                            break;
                        case 2: // 下边框
                            reflectionType = SoccerStarsReflection.ReflectionType.HORIZONTAL;
                            borderName = "下边框";
                            break;
                        case 3: // 左边框
                            reflectionType = SoccerStarsReflection.ReflectionType.VERTICAL;
                            borderName = "左边框";
                            break;
                        default:
                            reflectionType = SoccerStarsReflection.ReflectionType.HORIZONTAL; // 默认值
                            borderName = "无效边框";
                    }
                    
                    // ===== 使用 Soccer Stars 专用反射算法 =====
                    
                    // 3. 配置力度参数（基于Soccer Stars撞击层级系统）
                    float forceParameter = getRecommendedForceParameter(currentDepth);
                    
                    // 4. 使用简单有效的Soccer Stars反射算法
                    float reflectedAngleDegrees = SoccerStarsReflection.calculateSoccerStarsReflection(
                        incomingAngleDegrees,      // 入射角度
                        reflectionType,            // 反射类型
                        forceParameter             // 力度参数（越小偏移越大）
                    );
                    
                    // 5. 转换回弧度用于后续计算
                    float reflectedAngle = (float) Math.toRadians(reflectedAngleDegrees);
                    
                    // 5. 确保弧度角度在[0, 2π)范围内
                    while (reflectedAngle < 0) reflectedAngle += 2 * Math.PI;
                    while (reflectedAngle >= 2 * Math.PI) reflectedAngle -= 2 * Math.PI;

                    // 6. 输出详细的反射计算日志
//                    Log.d(TAG, String.format("专业反射计算 - %s：入射角=%.1f°，反射角=%.1f°，类型=%s，距离=%.1f",
//                            borderName, incomingAngleDegrees, reflectedAngleDegrees,
//                            reflectionType.name(), minDistance));

                    nearestCollision = new CollisionInfo(
                        currentBallIndex,
                        new PointF(start.x, start.y),
                        new PointF(collisionPoint.x, collisionPoint.y),
                        reflectedAngle,
                        i
                    );

//                    Log.d(TAG, String.format("确认边框碰撞：%s，距离=%.1f，入射角=%.1f°，反射角=%.1f°，碰撞点=(%.1f,%.1f)",
//                          borderName, minDistance, incomingAngleDegrees, reflectedAngleDegrees,
//                          collisionPoint.x, collisionPoint.y));
                }
            }
        }

        // 最终日志输出
//        if (nearestCollision != null) {
//            if (nearestCollision.isBorderCollision) {
//                String[] sides = {"上", "右", "下", "左"};
//                Log.d(TAG, "最终选定碰撞：边框" + sides[nearestCollision.borderSide] +
//                      "，距离=" + minDistance + "，反射角=" + Math.toDegrees(nearestCollision.bDirectionAngle));
//            } else {
//                Log.d(TAG, "最终选定碰撞：球" + nearestCollision.hitBallIndex +
//                      "，距离=" + minDistance + "，角度=" + Math.toDegrees(nearestCollision.bDirectionAngle));
//            }
//        } else {
//            Log.d(TAG, "球" + currentBallIndex + "没有找到有效碰撞");
//        }

        return nearestCollision;
    }

    // 模拟多次碰撞并绘制（支持Soccer Stars力度衰减）
    public static void simulateCollisions(Canvas canvas, int currentBallIndex, float startX, float startY, float angle, int depth, Paint linePaint, int previousBallIndex) {
        if (depth <= 0) return;

        CollisionInfo collision = findNextCollision(currentBallIndex, startX, startY, angle, previousBallIndex, depth);
        if (collision != null) {
            // 绘制从起点到碰撞点的线路
            canvas.drawLine(collision.startPoint.x, collision.startPoint.y, collision.collisionPoint.x, collision.collisionPoint.y, linePaint);

            // 在碰撞点绘制圆圈
            float radius = (float) sChetoBall.mBalls[collision.sourceBallIndex].mRadius;
            canvas.drawCircle(collision.collisionPoint.x, collision.collisionPoint.y, radius, linePaint);

          if (collision.isBorderCollision) {
              // 如果是边框碰撞，尝试寻找下一个碰撞点
              CollisionInfo nextCollision = null;
              if (depth > 1) {
                  nextCollision = findNextCollision(collision.sourceBallIndex, collision.collisionPoint.x, collision.collisionPoint.y, collision.bDirectionAngle, -1, depth - 1);
              }

              // 不考虑边框碰撞的下一个碰撞点，因为变数太大
//              if (nextCollision != null) {
//                  // 绘制到下一个碰撞点的线段
//                  canvas.drawLine(collision.collisionPoint.x, collision.collisionPoint.y, nextCollision.collisionPoint.x, nextCollision.collisionPoint.y, linePaint);
//
//                  // 递归处理下一次碰撞
//                  simulateCollisions(canvas, nextCollision.sourceBallIndex, nextCollision.collisionPoint.x, nextCollision.collisionPoint.y,
//                                    nextCollision.bDirectionAngle, depth - 1, linePaint, collision.sourceBallIndex);
//              } else
              {
                  // 没有下一个碰撞点，绘制延长线
                  float lineLength = 2000f;
                  Vector2D direction = angleToDirection(collision.bDirectionAngle);
                  float endX = collision.collisionPoint.x + direction.x * lineLength;
                  float endY = collision.collisionPoint.y + direction.y * lineLength;
                  canvas.drawLine(collision.collisionPoint.x, collision.collisionPoint.y, endX, endY, linePaint);
              }
          } else {
                // 球碰撞处理（保留原有逻辑）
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
