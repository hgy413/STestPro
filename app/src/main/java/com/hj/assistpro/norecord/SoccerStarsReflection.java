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
    //private static final String TAG = "SoccerStarsReflection";
    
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
        
//        Log.d(TAG, String.format("=== Soccer Stars 反射计算开始 ==="));
//        Log.d(TAG, String.format("入射角度: %.1f°", incomingAngleDegrees));
//        Log.d(TAG, String.format("反射类型: %s", reflectionType == ReflectionType.HORIZONTAL ? "水平反射" : "垂直反射"));
//        Log.d(TAG, String.format("力度参数: %.2f", forceParameter));
        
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
        
//        // 6. 输出详细计算结果
//        float actualDeviation = Math.abs(finalReflectionAngle - idealReflectionAngle);
//        String deviationDirection = finalReflectionAngle > idealReflectionAngle ? "增大" : "减小";
//
//        Log.d(TAG, String.format("理想反射: %.1f°", idealReflectionAngle));
//        Log.d(TAG, String.format("力度衰减: %.3f (力度参数: %.2f)", forceDecayFactor, forceParameter));
//        Log.d(TAG, String.format("计算偏移: %.1f°", angleDeviation));
//        Log.d(TAG, String.format("最终反射: %.1f°", finalReflectionAngle));
//        Log.d(TAG, String.format("实际偏移: %.1f° (%s，远离中轴)", actualDeviation, deviationDirection));
//        Log.d(TAG, String.format("物理效果: %s", actualDeviation > 5f ? "明显衰减" : actualDeviation > 1f ? "轻微衰减" : "几乎无衰减"));
//        Log.d(TAG, String.format("=== Soccer Stars 反射计算结束 ==="));
        
        return finalReflectionAngle;
    }
    
    /**
     * 计算理想几何反射角度（完美反射）- 基于数学坐标系
     * 
     * 数学坐标系特点：
     * • 原点在球位置
     * • x轴向右为正，y轴向上为正
     * • 逆时针旋转角度增加
     */
    private static float calculateIdealReflection(float incomingAngle, ReflectionType reflectionType) {
        if (reflectionType == ReflectionType.HORIZONTAL) {
            // 水平反射（上下边框）：关于水平轴对称
            // 入射角α → 反射角(360° - α) 或 (-α)
            return 360f - incomingAngle;
        } else {
            // 垂直反射（左右边框）：关于垂直轴对称  
            // 入射角α → 反射角(180° - α)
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
     * 计算角度偏移量（基于数学坐标系）
     * 
     * @param incomingAngle 入射角度
     * @param forceDecayFactor 力度衰减因子
     * @return 角度偏移量（度）
     */
    private static float calculateAngleDeviation(float incomingAngle, float forceDecayFactor) {
        // 基础偏移：力度衰减的核心效果
        // 力度越小，偏移越大（物理真实性）
        float maxDeviation = 25.0f; // 最大偏移角度
        
        // 应用力度衰减：forceDecayFactor越小，偏移越大
        float forceMultiplier = 1.0f - forceDecayFactor;  // 0.6→0.64, 0.4→0.84, 0.2→0.96
        
        // 基于入射角度调整偏移强度（45度附近最敏感）
        float angleEffectiveness = (float) Math.abs(Math.sin(Math.toRadians(incomingAngle * 2)));
        
        return maxDeviation * forceMultiplier * (0.5f + 0.5f * angleEffectiveness);
    }
    
    /**
     * 将偏移应用到理想反射角度 - 修复物理衰减方向
     * 
     * 真实物理衰减原理：
     * • 能量损失导致反射角"变钝"
     * • 偏移方向应远离中轴，向边界角度靠近
     * • 力度越小，偏移越明显
     */
    private static float applyDeviation(float idealAngle, float deviation, ReflectionType reflectionType) {
        
        float deviatedAngle;
        
        if (reflectionType == ReflectionType.HORIZONTAL) {
            // 水平反射（上下边框）：向更水平的方向偏移
            // 让反射角远离中轴（90°和270°），靠近水平轴（0°/360°和180°）
            
            if (idealAngle >= 270f || idealAngle <= 90f) {
                // 上半部分：向0°/360°方向偏移
                if (idealAngle >= 270f) {
                    deviatedAngle = idealAngle + deviation; // 315° → 340°方向
                } else {
                    deviatedAngle = idealAngle - deviation; // 45° → 20°方向  
                }
            } else {
                // 下半部分：向180°方向偏移
                if (idealAngle <= 180f) {
                    deviatedAngle = idealAngle + deviation; // 135° → 160°方向
                } else {
                    deviatedAngle = idealAngle - deviation; // 225° → 200°方向
                }
            }
            
        } else {
            // 垂直反射（左右边框）：向更垂直的方向偏移  
            // 让反射角远离中轴（0°/360°和180°），靠近垂直轴（90°和270°）
            
            if (idealAngle >= 0f && idealAngle <= 180f) {
                // 右半部分：向90°方向偏移
                if (idealAngle <= 90f) {
                    deviatedAngle = idealAngle + deviation; // 45° → 70°方向
                } else {
                    deviatedAngle = idealAngle - deviation; // 135° → 110°方向
                }
            } else {
                // 左半部分：向270°方向偏移
                if (idealAngle <= 270f) {
                    deviatedAngle = idealAngle + deviation; // 225° → 250°方向
                } else {
                    deviatedAngle = idealAngle - deviation; // 315° → 290°方向
                }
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
     * 修复后的物理衰减效果测试
     */
    public static void testForceEffects(float testAngle) {
        float[] forces = {1.0f, 0.6f, 0.4f, 0.2f}; // Soccer Stars实际使用的力度参数
        
//        Log.d(TAG, String.format("=== 修复后的物理衰减测试 (%.1f°入射角) ===", testAngle));
        
        for (float force : forces) {
            // 水平反射测试
            float horizontalResult = calculateSoccerStarsReflection(testAngle, ReflectionType.HORIZONTAL, force);
            float idealHorizontal = 360f - testAngle;
            float horizontalDeviation = Math.abs(horizontalResult - idealHorizontal);
            String horizontalDirection = horizontalResult > idealHorizontal ? "远离中轴" : "远离中轴";
            
            // 垂直反射测试  
            float verticalResult = calculateSoccerStarsReflection(testAngle, ReflectionType.VERTICAL, force);
            float idealVertical = 180f - testAngle;
            float verticalDeviation = Math.abs(verticalResult - idealVertical);
            String verticalDirection = verticalResult > idealVertical ? "远离中轴" : "远离中轴";
            
//            String ballType = "";
//            if (force == 0.6f) ballType = " (Ball A)";
//            else if (force == 0.4f) ballType = " (Ball B)";
//            else if (force == 0.2f) ballType = " (Ball C)";
//
//            Log.d(TAG, String.format("力度%.1f%s:", force, ballType));
//            Log.d(TAG, String.format("  水平反射: %.1f° → %.1f° (偏移%.1f°，%s)",
//                    idealHorizontal, horizontalResult, horizontalDeviation, horizontalDirection));
//            Log.d(TAG, String.format("  垂直反射: %.1f° → %.1f° (偏移%.1f°，%s)",
//                    idealVertical, verticalResult, verticalDeviation, verticalDirection));
//            Log.d(TAG, "");
        }
        
//        Log.d(TAG, "说明：力度越小，偏移越大，反射角越钝（远离中轴）");
//        Log.d(TAG, "====================================================");
    }
} 