// Copyright (c) Ideality Century, Inc. All Rights Reserved.


#include "ProbabilitySubsystem.h"

#include "Inventory_FunctionLibrary.h"
#include "ProbabilitySystem/ProbabilitySystemObjectLibrary.h"
#include "ProbabilitySystem/ProbabilitySystemStructLibrary.h"


// 修正权重随机选择，考虑品质调整
const FItemCategoryEntry* UProbabilitySubsystem::SelectEntryByWeight(
	const TArray<FItemCategoryEntry>& Entries,
	double TotalWeight,
	const FLootGenerationContext& Context)
{
	if (Entries.Num() == 0 || TotalWeight <= 0.0f)
		return nullptr;

	// 计算调整后的总权重
	double AdjustedTotalWeight = 0.0f;
	TArray<double> AdjustedWeights;
    
	for (const auto& Entry : Entries)
	{
		double AdjustedWeight = Entry.Weight;
        
		// 如果是具体物品，应用品质调整
		if (!Entry.bIsCategory)
		{
			if (Entry.ItemStaticData)
			{
				auto ItemData = UInventoryBlueprintFunctionLibrary::GetItemStaticData(Entry.ItemStaticData);
				if (!ItemData) return nullptr;
				
				EQualityType ItemQuality = ItemData->ItemDefault.Quality;
				if (Context.QualityWeightAdjustments.Contains(ItemQuality))
				{
					AdjustedWeight *= Context.QualityWeightAdjustments[ItemQuality];
				}
			}
		}
        
		AdjustedWeights.Add(AdjustedWeight);
		AdjustedTotalWeight += AdjustedWeight;
	}

	if (AdjustedTotalWeight <= 0.0f)
		return nullptr;

	// 使用调整后的权重进行选择
	float RandomValue = FMath::Clamp(FMath::FRand() * AdjustedTotalWeight, 0.0f, AdjustedTotalWeight - KINDA_SMALL_NUMBER);
    
	double CurrentSum = 0.0f;
	for (int32 i = 0; i < AdjustedWeights.Num(); ++i)
	{
		CurrentSum += AdjustedWeights[i];
		if (RandomValue <= CurrentSum)
		{
			return &Entries[i];
		}
	}

	return &Entries.Last();
}

void UProbabilitySubsystem::ExtractItemsFromCategory(
	const UItemCategoryDataAsset* Category,
	int32 Depth,
	TArray<FLootResultItem>& OutResults,
	const FLootGenerationContext& Context)
{
	if (!Category || Depth >= Context.MaxRecursionDepth)
		return;
	
	double TotalWeight = Category->GetTotalWeight();
	if (TotalWeight <= 0)
		return;

	// 使用修正后的选择函数，传入Context
	const FItemCategoryEntry* SelectedEntry = SelectEntryByWeight(Category->CategoryEntries, TotalWeight, Context);
	if (!SelectedEntry)
		return;

	if (SelectedEntry->bIsCategory)
	{
		// 递归处理嵌套分类
		if (UItemCategoryDataAsset* NestedCategory = SelectedEntry->NestedCategory.LoadSynchronous())
		{
			ExtractItemsFromCategory(NestedCategory, Depth + 1, OutResults, Context);
		}
	}
	else
	{
		// 处理具体物品
		if (SelectedEntry->ItemStaticData)
		{
			if (PassesQualityFilter(SelectedEntry->ItemStaticData, Context.MinQuality))
			{
				FLootResultItem LootItem;
				LootItem.ItemStaticDataClass = SelectedEntry->ItemStaticData;
				auto a = SelectedEntry->QuantityRange.GetLowerBound();
				auto b = SelectedEntry->QuantityRange.GetUpperBound();
				LootItem.Quantity = FMath::RandRange(a.GetValue(), b.GetValue());
				OutResults.Add(LootItem);
			}
		}
	}
}


TArray<FLootResultItem> UProbabilitySubsystem::GenerateLootForContainer(
	const FContainerLootConfig& ContainerConfig,
	const APlayerState* LootingPlayer,
	const FGameplayTagContainer& ContextTags)
{
	TArray<FLootResultItem> Results;
	UItemCategoryDataAsset* LootCategory = ContainerConfig.LootCategory.Get();
	
	if (!ContainerConfig.LootCategory.ToSoftObjectPath().IsValid())
		return Results;
	if (!ContainerConfig.LootCategory.Get())
		LootCategory = ContainerConfig.LootCategory.LoadSynchronous();
	if (!LootCategory)
		return Results;

	// 准备上下文
	FLootGenerationContext Context;
	Context.MinQuality = ContainerConfig.MinQuality;
    
	// 计算品质倍率和数量倍率
	FProbabilityMultipliers Multipliers = CalculateDynamicMultipliers(LootingPlayer, ContextTags);
	Context.QualityWeightAdjustments = Multipliers.QualityAdjustments;
	Context.ContextTags = ContextTags;

	// 确定抽取次数
	int32 PickCount = FMath::RandRange(
		ContainerConfig.PickCountRange.GetLowerBound().GetValue(),
		ContainerConfig.PickCountRange.GetUpperBound().GetValue()
	);

	// 多次抽取
	for (int32 i = 0; i < PickCount; i++)
	{
		ExtractItemsFromCategory(LootCategory, 0, Results, Context);
	}

	return Results;
}


bool UProbabilitySubsystem::PassesQualityFilter(TSubclassOf<UItemStaticData> ItemStaticData, EQualityType MinQuality)
{
	if (!ItemStaticData) return false;
    
	// 将品质枚举转换为数值进行比较
	auto GetQualityValue = [](EQualityType Quality) -> int32 {
		switch(Quality)
		{
		case EQualityType::White: return 0;
		case EQualityType::Green: return 1;
		case EQualityType::Blue: return 2;
		case EQualityType::Purple: return 3;
		case EQualityType::Gold: return 4;
		case EQualityType::Red: return 5;
		default: return 0;
		}
	};
	
	// 将品质枚举转换为数值进行比较
	auto GetQuality = [](const UItemStaticData* Item) -> int32 {
		EQualityType Quality=EQualityType::White;
		
		if (Item)Quality = Item->ItemDefault.Quality;
		
		switch(Quality)
		{
		case EQualityType::White: return 0;
		case EQualityType::Green: return 1;
		case EQualityType::Blue: return 2;
		case EQualityType::Purple: return 3;
		case EQualityType::Gold: return 4;
		case EQualityType::Red: return 5;
		default: return 0;
		}
	};
	
	return GetQuality(UInventoryBlueprintFunctionLibrary::GetItemStaticData(ItemStaticData)) >= GetQualityValue(MinQuality);
}

float UProbabilitySubsystem::GetPlayerLuckValue(const APlayerState* PlayerState)
{
	return 1.0f;
}


float UProbabilitySubsystem::GetPlayerScavengingBonus(const APlayerState* PlayerState)
{
	return 1.0f;
}

TMap<EQualityType, float> UProbabilitySubsystem::GetPlayerQualityAdditive(const APlayerState* PlayerState)
{
	TMap<EQualityType, float> QualityAdjustments={
		{EQualityType::White, 0.0f},
		{EQualityType::Green, 0.1f},
		{EQualityType::Blue, 0.2f},
		{EQualityType::Purple, 0.3f},
		{EQualityType::Gold, 0.5f},
		{EQualityType::Red, 0.8f}
	};
	return QualityAdjustments;
}

FProbabilityMultipliers UProbabilitySubsystem::CalculateDynamicMultipliers(
	const APlayerState* LootingPlayer,
	const FGameplayTagContainer& ContextTags)
{
	FProbabilityMultipliers Multipliers;
    
	// 默认所有品质的倍率为1.0
	Multipliers.QuantityMultiplier = 1.0f;

	if (!LootingPlayer)
		return Multipliers;

	// 根据玩家属性调整品质概率
	// 示例：幸运值主要影响高品质物品的概率
	float LuckBonus = GetPlayerLuckValue(LootingPlayer); // 需要您实现这个函数
	TMap<EQualityType, float> QualityBonus = GetPlayerQualityAdditive(LootingPlayer); // 需要您实现这个函数
	
	// 高品质物品获得更高的概率加成
	for( auto It = Multipliers.QualityAdjustments.CreateIterator(); It; ++It )
	{
		It.Value() += FMath::Max(LuckBonus * QualityBonus[It.Key()],-1);
	}
	
	// 数量倍率可以受其他属性影响，但与幸运值解耦
	Multipliers.QuantityMultiplier = GetPlayerScavengingBonus(LootingPlayer); // 搜刮技能影响数量

	return Multipliers;
}
