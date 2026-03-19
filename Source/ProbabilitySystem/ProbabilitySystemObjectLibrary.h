// Copyright (c) Ideality Century, Inc. All Rights Reserved.
// Author: PCirno

#pragma once

#include "ProbabilitySystemStructLibrary.h"
#include "CoreMinimal.h"
#include "ProbabilitySystemObjectLibrary.generated.h"


// 物品分类数据资产
UCLASS(BlueprintType)
class PROBABILITYSYSTEM_API UItemCategoryDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Loot")
	FName CategoryID;
    
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Loot")
	TArray<FItemCategoryEntry> CategoryEntries;

	// 计算总权重用于随机选择
	UFUNCTION(BlueprintCallable)
	double GetTotalWeight() const;
};

inline double UItemCategoryDataAsset::GetTotalWeight() const
{
	double TotalWeight = 0.0f;
	for (const FItemCategoryEntry& Entry : CategoryEntries)
	{
		TotalWeight += Entry.Weight;
	}
	return TotalWeight;
}

//
// /**
//  * 物品的静态数据
//  */
// UCLASS(BlueprintType, Blueprintable, Meta=(IsBlueprintBase=true))
// class JINVENTORYSYSTEM_API UItemStaticData : public UObject
// {
// 	GENERATED_BODY()
//
// public:
// 	UItemStaticData();
//
// 	virtual ~UItemStaticData() override;
// 	virtual void BeginDestroy() override;
//
// public:
// 	virtual bool NeedUpdate(const UDataTable* DataTable);
// 	virtual void PostLoad() override;
// 	virtual void PostInitProperties() override;
// 	virtual void InitializeDefaults();
// 	virtual bool NeedInitializeDefaults(FName PropertyName);
//
// #if WITH_EDITOR
// 	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
// 	void HandleObjectPreSave(UObject* Object, FObjectPreSaveContext SaveContext);
// 	FDelegateHandle PreSaveHandle;
// #endif
//
// 	UFUNCTION(BlueprintPure, BlueprintCallable)
// 	bool GetStackable() const;
//
// public:
// 	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
// 	TObjectPtr<UDataTable> ItemDefaultsDataTable;
//
// 	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
// 	FName ItemID;
//
// 	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly)
// 	FItemDefault ItemDefault;
// };
//
// UCLASS(BlueprintType, Blueprintable)
// class JINVENTORYSYSTEM_API UEquipmentStaticData : public UItemStaticData
// {
// 	GENERATED_BODY()
// 	GENERATED_INVENTORY_OVERRIDE_FUNC(Equipment)
//
// public:
// 	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
// 	TObjectPtr<UDataTable> EquipmentDefaultsDataTable;
//
// 	UPROPERTY(VisibleDefaultsOnly,BlueprintReadOnly)
// 	FEquipmentDefault EquipmentDefault; 
// };
