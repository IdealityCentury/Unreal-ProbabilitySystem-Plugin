// Copyright (c) Ideality Century, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "ProbabilitySystem/ProbabilitySystemStructLibrary.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "ProbabilitySubsystem.generated.h"

class UItemCategoryDataAsset;
enum class EQualityType : uint8;
class UItemStaticData;
struct FItemCategoryEntry;
struct FContainerLootConfig;
struct FLootResultItem;

// 搜刮生成上下文
// 修正搜刮生成上下文
struct FLootGenerationContext
{
    EQualityType MinQuality;
    float QualityMultiplier = 1.0f;  // 品质概率倍率（替代之前的LuckMultiplier）
    FGameplayTagContainer ContextTags;
    int32 MaxRecursionDepth = 3;
    
    // 品质权重调整表
    TMap<EQualityType, float> QualityWeightAdjustments;
};
/**
 * 
 */
UCLASS()
class PROBABILITYSYSTEM_API UProbabilitySubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
public:
	// 核心搜刮函数
	UFUNCTION(BlueprintCallable)
	TArray<FLootResultItem> GenerateLootForContainer(
		const FContainerLootConfig& ContainerConfig,
		const APlayerState* LootingPlayer, // 搜刮的玩家，用于获取属性
		const FGameplayTagContainer& ContextTags // 搜刮上下文标签
	);

protected:
	// 递归从分类中抽取物品
	void ExtractItemsFromCategory(
		const UItemCategoryDataAsset* Category,
		int32 Depth,
		TArray<FLootResultItem>& OutResults,
		const FLootGenerationContext& Context
	);

	// 权重随机选择
	static const FItemCategoryEntry* SelectEntryByWeight(const TArray<FItemCategoryEntry>& Entries, double TotalWeight, const FLootGenerationContext& Context);

	// 品质过滤
	static bool PassesQualityFilter(TSubclassOf<UItemStaticData> ItemStaticData, EQualityType MinQuality);
	
	float GetPlayerLuckValue(const APlayerState* PlayerState);

	float GetPlayerScavengingBonus(const APlayerState* PlayerState);

	TMap<EQualityType, float> GetPlayerQualityAdditive(const APlayerState* PlayerState);
	
	FProbabilityMultipliers CalculateDynamicMultipliers(const APlayerState* LootingPlayer,const FGameplayTagContainer& ContextTags);
};
