# ProbabilitySystem - Dynamic Loot & Drop Framework for UE5

<p align="center">
  <a href="#english-version">English</a> | <a href="#chinese-version">中文版</a>
</p>

---

<a name="english-version"></a>
## 🇬🇧 English Version

**ProbabilitySystem** is a robust Unreal Engine 5 subsystem designed for sophisticated loot generation and randomized drop mechanics. It allows developers to create complex, multi-layered loot tables with dynamic probability adjustments based on player states and environmental contexts.

### 🚀 Key Technical Features
* **Weighted Selection with Adjustments**: Implements a corrected weight-based selection algorithm that dynamically scales probabilities based on item quality and player luck.
* **Recursive Category Extraction**: Supports nested `ItemCategoryDataAsset` structures, allowing for deep, hierarchical loot table design.
* **Dynamic Multipliers**: Features a `CalculateDynamicMultipliers` logic that adjusts drop rates for specific qualities (e.g., Rare, Epic, Legendary) based on the looting player's attributes.
* **Quality Filtering**: Integrated `PassesQualityFilter` system to ensure dropped items meet minimum quality requirements set by the container or context.
* **Container-Based Generation**: Provides a high-level API `GenerateLootForContainer` to handle multi-pick loot rolls for world containers.

### 🛠️ Core Logic Overview
1. **Context-Aware**: Uses `FLootGenerationContext` to pass quality adjustments and recursion limits through the generation stack.
2. **Quality-Weighted**: Specifically adjusts the "weight" of individual items within a category based on their `EQualityType`.

---

<a name="chinese-version"></a>
## 🇨🇳 中文版

**ProbabilitySystem** 是一款专为虚幻引擎 5 开发的高级爆率与随机掉落子系统。它支持复杂的层级化掉落表配置，并能根据玩家状态、环境上下文动态调整物品产出概率。

### 🚀 核心技术特性
* **带权重的动态选择**：实现了修正后的权重随机算法，可根据物品品质和玩家幸运值动态缩放中奖概率 。
* **递归分类抽取**：支持嵌套的 `ItemCategoryDataAsset` 结构，允许设计深层级的逻辑掉落表（如：大类 -> 子类 -> 具体物品） 。
* **动态倍率补偿**：内置 `CalculateDynamicMultipliers` 逻辑，可根据搜刮者的属性调整特定品质（如：白色、绿色、紫色、金色等）的出现概率 。
* **品质过滤机制**：集成 `PassesQualityFilter` 系统，确保掉落物符合容器或场景设定的最低品质要求 。
* **容器化生成接口**：提供高层接口 `GenerateLootForContainer`，一键处理容器的多轮抽取逻辑 。

### 🛠️ 核心逻辑说明
1. **上下文相关**：通过 `FLootGenerationContext` 在生成栈中传递品质调整参数和最大递归深度，防止死循环 。
2. **基于品质的权重修正**：在抽取过程中，系统会根据物品的 `EQualityType` 实时修正其在分类中的原始权重 。

---

## 🤝 Community & Contribution / 社区与贡献
This project is part of the **《InfernoHeart》** ecosystem. 
本项目是 **《InfernoHeart》** 战术射击游戏技术生态的一部分：
* **Fork** and **Pull Request** are welcome.
* Use **Issues** to discuss probability algorithms or report bugs.