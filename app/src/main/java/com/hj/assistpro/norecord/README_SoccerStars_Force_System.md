# Soccer Stars 力度衰减系统说明

## 🎯 系统概述

本系统完美模拟了Miniclip的Soccer Stars游戏中的力度衰减特性，实现了真实的多层级撞击物理效果。

## 🏈 Soccer Stars 游戏机制

在Soccer Stars游戏中：
- **大球（玩家球）** 撞击 **小球（足球）**
- 力量随撞击层级递减
- 每次撞击都会损失能量

## ⚡ 力度衰减规则

### 撞击层级定义
```
初始状态：Ball A (玩家大球)
├── 第1层：Ball A 直接撞边框     → 力度 0.6 (强反射)
├── 第2层：Ball A → Ball B → 撞边  → 力度 0.4 (中等反射)  
├── 第3层：Ball A → Ball B → Ball C → 撞边 → 力度 0.2 (弱反射)
└── 更深层：继续递减至最小值 0.1 (极弱反射)
```

### 力度参数计算公式
```java
int collisionLevel = initialDepth - currentDepth + 1;

switch (collisionLevel) {
    case 1: forceParameter = 0.6f; // Ball A 直接撞边
    case 2: forceParameter = 0.4f; // Ball B 撞边  
    case 3: forceParameter = 0.2f; // Ball C 撞边
    default: forceParameter = Math.max(0.1f, 0.6f - (collisionLevel - 1) * 0.2f);
}
```

## 📊 反射效果对比

### 45度入射角示例

| 撞击层级 | 球类型 | 力度参数 | 理想反射 | 实际反射 | 偏移量 | 衰减效果 |
|---------|--------|----------|----------|----------|--------|----------|
| 1 | Ball A (起始球) | 0.60 | 315° | ~307° | ~8° | 强反射 |
| 2 | Ball B (一级撞击) | 0.40 | 315° | ~301° | ~14° | 中等反射 |
| 3 | Ball C (二级撞击) | 0.20 | 315° | ~295° | ~20° | 弱反射 |
| 4 | Ball D (深层撞击) | 0.10 | 315° | ~290° | ~25° | 极弱反射 |

### 观察规律
- **力度越小，偏移越大** ✅
- **撞击层级越深，能量损失越明显** ✅  
- **完美模拟Soccer Stars的物理特性** ✅

## 🛠️ 技术实现

### 核心算法
1. **深度追踪**：通过 `initialDepth` 和 `currentDepth` 计算撞击层级
2. **力度衰减**：基于层级自动调整 `forceParameter`
3. **物理计算**：使用 `SoccerStarsReflection` 算法应用衰减
4. **智能预测**：在轨迹绘制中实时应用衰减效果

### 关键方法
```java
// 主要力度计算方法
getRecommendedForceParameter(int initialDepth, int currentDepth)

// 碰撞检测方法
findNextCollision(..., int initialDepth, int currentDepth)

// 轨迹模拟方法  
simulateCollisions(..., int initialDepth)
```

## 🎮 使用效果

### 实际游戏表现
- **Ball A 撞边**：反弹有力，角度偏移较小
- **Ball B 撞边**：反弹中等，有明显的能量损失
- **Ball C 撞边**：反弹较弱，大幅偏离理想角度
- **更深层次**：几乎没有反弹力，最真实的物理效果

### 视觉效果
```
Ball A ━━━━━━━┓
            ┃ 强反射，角度偏移小
            ┗━━━━━━━▶

Ball B ━━━━━┓
          ┃ 中等反射，明显偏移  
          ┗━━━━▶

Ball C ━━━┓
        ┃ 弱反射，大幅偏移
        ┗━━▶
```

## 🔧 调试功能

### 详细日志输出
```
=== Soccer Stars 碰撞检测 ===
球索引: 2, 前一个球: 1
运动角度: 45.0°
撞击层级: 2 (初始深度: 12, 当前深度: 11)
当前球类型: Ball B (一级撞击)

Soccer Stars 力度计算：初始深度=12，当前深度=11，撞击层级=2，力度参数=0.40

=== Soccer Stars 反射计算开始 ===
入射角度: 45.0°
反射类型: 水平反射
力度参数: 0.40
理想反射: 315.0°
实际反射: 301.2°
实际偏移: 13.8°
```

### 力度衰减系统测试
运行 `DrawPro.previewForceEffects()` 可查看完整的衰减效果对比。

## ✨ 系统优势

1. **真实物理**：完美模拟Soccer Stars的力度衰减
2. **智能分层**：自动识别撞击层级并应用对应力度
3. **精确计算**：基于专业物理算法，效果自然
4. **易于调试**：详细的日志输出，便于效果调优
5. **高性能**：轻量级计算，不影响游戏流畅度

## 🚀 未来扩展

可考虑添加：
- 球的重量差异影响
- 撞击角度对力度传递的影响  
- 更复杂的能量损失模型
- 不同材质的反弹系数

---

**Soccer Stars 力度衰减系统** - 让您的台球辅助工具拥有最真实的物理表现！🎱⚽ 