package com.hj.assistpro.norecord;

import android.util.Log;

/**
 * Soccer Stars 专用反射计算算法
 * 
 * 设计原则：
 * 1. 简单直接：不使用复杂的多象限转换
 * 2. 力度可控：力度参数直接影响最终反射角度
 * 3. 真实物理：模拟真实的能量损失和角度偏移
 * 4. 易于调试：清晰的计算步骤和详细日志
 */
public class SoccerStarsReflection {
    private static final String TAG = "SoccerStarsReflection";
    
    // ===== Soccer Stars 专用反射类型枚举 =====
    public enum ReflectionType {
        HORIZONTAL,    // 水平反射（上下边框碰撞）
        VERTICAL       // 垂直反射（左右边框碰撞）
    }
    
    /**
     * 计算Soccer Stars的反射角度
     * 
     * @param incomingAngleDegrees 入射角度（0-360度）
     * @param reflectionType 反射类型（HORIZONTAL=上下边框，VERTICAL=左右边框）
     * @param forceParameter 力度参数（0.0-1.0，越小偏移越大）
     * @return 反射角度（0-360度），已应用力度衰减
     */
    public static float calculateSoccerStarsReflection(float incomingAngleDegrees, 
                                                      ReflectionType reflectionType, 
                                                      float forceParameter) {
        
        Log.d(TAG, String.format("=== Soccer Stars 反射计算开始 ==="));
        Log.d(TAG, String.format("入射角度: %.1f°", incomingAngleDegrees));
        Log.d(TAG, String.format("反射类型: %s", reflectionType == ReflectionType.HORIZONTAL ? "水平反射" : "垂直反射"));
        Log.d(TAG, String.format("力度参数: %.2f", forceParameter));
        
        // 1. 计算理想几何反射角度
        float idealReflectionAngle = calculateIdealReflection(incomingAngleDegrees, reflectionType);
        
        // 2. 计算力度衰减效果
        float forceDecayFactor = calculateForceDecay(forceParameter);
        
        // 3. 计算角度偏移量
        float angleDeviation = calculateAngleDeviation(incomingAngleDegrees, forceDecayFactor);
        
        // 4. 应用偏移到理想反射角度
        float finalReflectionAngle = applyDeviation(idealReflectionAngle, angleDeviation, reflectionType);
        
        // 5. 规范化角度
        finalReflectionAngle = normalizeAngle(finalReflectionAngle);
        
        // 6. 输出详细计算结果
        Log.d(TAG, String.format("理想反射: %.1f°", idealReflectionAngle));
        Log.d(TAG, String.format("力度衰减: %.3f", forceDecayFactor));
        Log.d(TAG, String.format("角度偏移: %.1f°", angleDeviation));
        Log.d(TAG, String.format("最终反射: %.1f°", finalReflectionAngle));
        Log.d(TAG, String.format("实际偏移: %.1f°", Math.abs(finalReflectionAngle - idealReflectionAngle)));
        Log.d(TAG, String.format("=== Soccer Stars 反射计算结束 ==="));
        
        return finalReflectionAngle;
    }
    
    /**
     * 计算理想几何反射角度（完美反射）
     */
    private static float calculateIdealReflection(float incomingAngle, ReflectionType reflectionType) {
        if (reflectionType == ReflectionType.HORIZONTAL) {
            // 水平反射：关于水平轴对称
            return 360f - incomingAngle;
        } else {
            // 垂直反射：关于垂直轴对称
            return 180f - incomingAngle;
        }
    }
    
    /**
     * 计算力度衰减因子
     * 
     * @param forceParameter 力度参数（0.0-1.0）
     * @return 衰减因子（0.0-1.0，越小表示衰减越大）
     */
    private static float calculateForceDecay(float forceParameter) {
        // 非线性衰减公式：确保力度小时衰减明显
        // force = 1.0 → decay = 1.0 (无衰减)
        // force = 0.7 → decay = 0.49 (中等衰减)
        // force = 0.5 → decay = 0.25 (明显衰减)
        // force = 0.3 → decay = 0.09 (大幅衰减)
        return forceParameter * forceParameter;
    }
    
    /**
     * 计算角度偏移量
     * 
     * @param incomingAngle 入射角度
     * @param forceDecayFactor 力度衰减因子
     * @return 角度偏移量（度）
     */
    private static float calculateAngleDeviation(float incomingAngle, float forceDecayFactor) {
        // 基础偏移：基于入射角度的非线性函数
        // 45度附近偏移最大，0度和90度附近偏移较小
        float baseDeviation = (float) (15.0 * Math.sin(Math.toRadians(incomingAngle * 2))) + 10.0f;
        
        // 应用力度衰减：力度越小，偏移越大
        float forceMultiplier = 1.0f - forceDecayFactor;  // forceDecayFactor越小，multiplier越大
        
        return Math.abs(baseDeviation * forceMultiplier);
    }
    
    /**
     * 将偏移应用到理想反射角度
     */
    private static float applyDeviation(float idealAngle, float deviation, ReflectionType reflectionType) {
        // 偏移方向：模拟物理现象中的能量损失方向
        // 通常朝向更"钝"的角度偏移
        
        float deviatedAngle;
        if (reflectionType == ReflectionType.HORIZONTAL) {
            // 水平反射：一般向更水平的方向偏移
            if (idealAngle > 180f) {
                deviatedAngle = idealAngle + deviation;  // 向上偏移
            } else {
                deviatedAngle = idealAngle - deviation;  // 向下偏移
            }
        } else {
            // 垂直反射：一般向更垂直的方向偏移
            if (idealAngle > 90f && idealAngle < 270f) {
                deviatedAngle = idealAngle + deviation;  // 向右偏移
            } else {
                deviatedAngle = idealAngle - deviation;  // 向左偏移
            }
        }
        
        return deviatedAngle;
    }
    
    /**
     * 规范化角度到[0, 360)范围
     */
    private static float normalizeAngle(float angle) {
        while (angle < 0) angle += 360f;
        while (angle >= 360f) angle -= 360f;
        return angle;
    }
    
    /**
     * 力度参数效果测试
     */
    public static void testForceEffects(float testAngle) {
        float[] forces = {1.0f, 0.8f, 0.6f, 0.4f, 0.2f};
        
        Log.d(TAG, String.format("=== 力度参数测试 (%.1f°入射角) ===", testAngle));
        
        for (float force : forces) {
            float horizontalResult = calculateSoccerStarsReflection(testAngle, ReflectionType.HORIZONTAL, force);
            float verticalResult = calculateSoccerStarsReflection(testAngle, ReflectionType.VERTICAL, force);
            
            float idealHorizontal = 360f - testAngle;
            float idealVertical = 180f - testAngle;
            
            float horizontalDeviation = Math.abs(horizontalResult - idealHorizontal);
            float verticalDeviation = Math.abs(verticalResult - idealVertical);
            
            Log.d(TAG, String.format("力度%.1f: 水平偏移=%.1f°, 垂直偏移=%.1f°", 
                    force, horizontalDeviation, verticalDeviation));
        }
        
        Log.d(TAG, "================================");
    }
} 