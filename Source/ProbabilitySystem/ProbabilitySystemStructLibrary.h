// Copyright (c) Ideality Century, Inc. All Rights Reserved.
// Author: PCirno

#pragma once

#include "ProbabilitySystemEnumLibrary.h"
#include "GameplayTagContainer.h"
#include "InventoryObjectLibrary.h"

#include "ProbabilitySystemStructLibrary.generated.h"

// DECLARE_MULTICAST_DELEGATE(FOnContentHasBeenModified);
//

class UItemCategoryDataAsset;
// 物品分类条目
USTRUCT(BlueprintType)
struct FItemCategoryEntry
{
	GENERATED_BODY()

	// 可以是具体物品或嵌套分类
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsCategory = false;
    
	// 具体物品引用
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "!bIsCategory"))
	TSubclassOf<UItemStaticData> ItemStaticData;
    
	// 嵌套分类引用  
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "bIsCategory"))
	TSoftObjectPtr<UItemCategoryDataAsset> NestedCategory;
	
	// 数量范围
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "!bIsCategory"))
	FInt32Range QuantityRange = FInt32Range(1, 1);

	// 权重
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Weight = 1.0f;
};

USTRUCT(BlueprintType)
struct FContainerLootConfig
{
	GENERATED_BODY()

	// 使用的物品分类
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSoftObjectPtr<UItemCategoryDataAsset> LootCategory;
    
	// 随机抽取次数范围
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FInt32Range PickCountRange = FInt32Range(1, 3);
    
	// 容器最低品质要求
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EQualityType MinQuality = EQualityType::White;
    
	// 品质概率倍率（影响获得高品质物品的概率）
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float QualityMultiplier = 1.0f;
};

// 单次搜刮结果
USTRUCT(BlueprintType)
struct FLootResultItem
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	TSubclassOf<UItemStaticData> ItemStaticDataClass;
    
	UPROPERTY(BlueprintReadOnly)
	int32 Quantity = 1;
    
	UPROPERTY(BlueprintReadOnly)
	bool bRotated = false;
};

USTRUCT(BlueprintType)
struct FProbabilityMultipliers
{
	GENERATED_BODY()

	// 品质权重调整表
	UPROPERTY(BlueprintReadOnly)
	TMap<EQualityType, float> QualityAdjustments={
		{EQualityType::White, 1.0f},
		{EQualityType::Green, 1.0f},
		{EQualityType::Blue, 1.0f},
		{EQualityType::Purple, 1.0f},
		{EQualityType::Gold, 1.0f},
		{EQualityType::Red, 1.0f}
	};

	// 数量倍率
	UPROPERTY(BlueprintReadOnly)
	float QuantityMultiplier = 1.0f;
};

// USTRUCT(BlueprintType)
// struct FContainerDefaultInfo
// {
// 	GENERATED_BODY()
//
// 	UPROPERTY(BlueprintReadOnly, EditAnywhere)
// 	ESlotType ContainerType;
//
// 	UPROPERTY(BlueprintReadOnly, EditAnywhere)
// 	EContainerRule NestingRule;
//
// 	UPROPERTY(BlueprintReadOnly, EditAnywhere)
// 	TArray<EJItemType> BannedItemTypes;
//
// 	UPROPERTY(BlueprintReadOnly, EditAnywhere)
// 	TArray<FName> AllowedTags;
//
// 	UPROPERTY(BlueprintReadOnly, EditAnywhere)
// 	TArray<FName> NeedTags;
//
// 	UPROPERTY(BlueprintReadOnly, EditAnywhere)
// 	FIntPoint ContainerSize;
//
// 	UPROPERTY(BlueprintReadOnly, EditAnywhere)
// 	TArray<FSlotInfo> SlotInfo;
//
// 	UPROPERTY(BlueprintReadOnly, EditAnywhere)
// 	bool bNeedSearch = false;
//
// 	// UPROPERTY(BlueprintReadOnly,EditAnywhere)
// 	// bool bNeedClearSearch=false;
// };
//
// USTRUCT(BlueprintType)
// struct FItemDefault : public FTableRowBase
// {
// 	GENERATED_BODY()
//
// 	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
// 	FText DisplayName;
//
// 	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
// 	FText Description;
//
// 	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
// 	FText MiniDisplayName;
//
// 	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
// 	TObjectPtr<UTexture2D> Texture;
// 	
// 	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
// 	TObjectPtr<UStaticMesh> PickupMesh;
// 	
// 	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
// 	FIntPoint ItemSize={1,1};
// 	
// 	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
// 	EJItemType ItemType;
// 	
// 	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
// 	TSet<FName> HasTags;
// 	
// 	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
// 	bool bStackable;
// 	
// 	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
// 	int32 MaxStackSize=1;
// 	
// 	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
// 	TArray<ESlotType> DroppableSlotTypes;	// 改为uint8，匹配还是使用这个变量，在子类图表使用分开的枚举类型，添加一个新枚举，通过函数匹配到底层的uint8上面，TODO: 但是配置容器Slot时要显示全部的话，需要一个全的枚举，在编辑器上面显示全部的问题，需要考虑
//
// 	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
// 	TObjectPtr<UItemInventoryConfig> SubInventoryDefaultConfig;
// 	
// 	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
// 	TObjectPtr<USoundBase> DragStartingSound;
//
// 	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
// 	TObjectPtr<USoundBase> DragEndingSound;
// 	
// 	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
// 	EQualityType Quality=EQualityType::White;
// 	
// 	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
//     bool UseCustomBrush;
//     	
// 	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
// 	FSlateBrush CustomBrush;
// 	
// 	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
// 	float CustomSearchTime;
// 	
// 	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
// 	TSubclassOf<AItemActor> ItemActorClass;
// 	
// 	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
// 	TSubclassOf<UItemDynamicData> ItemDynamicDataClass = UItemDynamicData::StaticClass();
//
// 	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
// 	FVector DroppedOffsetLocation=FVector::ZeroVector;
//
// 	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
// 	FRotator DroppedOffsetRotator=FRotator::ZeroRotator;
//
// 	// Gameplay ability sets to grant when this is equipped
// 	UPROPERTY(EditDefaultsOnly, Category="Equipment")
// 	TArray<TObjectPtr<const UCoreAbilitySet>> AbilitySetsToGrant;
//
// 	// 道具触发的GA
// 	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
// 	TArray<TSubclassOf<class UGameplayAbility>> GrantedAbilities;
//
// 	// 道具装备时触发的GE
// 	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
// 	TArray<TSubclassOf<class UGameplayEffect>> OngoingEffects;
// 	
// 	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
// 	bool Hidden;
// };
//
// USTRUCT(BlueprintType)
// struct FEquipmentDefault : public FTableRowBase
// {
// 	GENERATED_BODY()
//
// 	UPROPERTY(BlueprintReadOnly, EditAnywhere, meta=(DisplayName="ThirdPersonEquipmentLayerAnimClass"))
// 	TSubclassOf<UAnimInstance> EquipmentLayerAnimClass;
//
// 	UPROPERTY(BlueprintReadOnly, EditAnywhere, meta=(DisplayName="FirstPersonEquipmentLayerAnimClass"))
// 	TSubclassOf<UAnimInstance> FirstPersonEquipmentLayerAnimClass;
//
// 	UPROPERTY(BlueprintReadOnly, EditAnywhere)
// 	TObjectPtr<USkeletalMesh> EquipmentMesh;
//
// 	// 装备的声音提示
// 	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
// 	TObjectPtr<USoundCue> FirstEquippedSound;
//
// 	// 装备的声音提示
// 	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
// 	TObjectPtr<USoundCue> EquippedSound;
//
// 	// 装备的声音提示
// 	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
// 	TObjectPtr<USoundCue> UnEquippedSound;
// };
//
// USTRUCT(BlueprintType)
// struct FItemInfoData
// {
// 	GENERATED_BODY()
//
// 	UPROPERTY(BlueprintReadOnly, EditAnywhere)
// 	bool bRotated=false;
//
// 	UPROPERTY(BlueprintReadOnly, EditAnywhere)
// 	int32 ItemAmount=1;
//
// 	UPROPERTY(BlueprintReadOnly, EditAnywhere)
// 	int32 CurrentSlotID=-1;
//
// 	UPROPERTY(BlueprintReadOnly, EditAnywhere)
// 	TArray<int32> ContainerUIDs;
// };
//
// USTRUCT(BlueprintType)
// struct FFindResultData
// {
// 	GENERATED_BODY()
//
// 	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
// 	TObjectPtr<UContainer> Container;
//
// 	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
// 	int32 FindFoundSlotID;
//
// 	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
// 	int32 FindAmount;
//
// 	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
// 	bool FindRotated;
// };
//
// UCLASS()
// class JINVENTORYSYSTEM_API UItemInventoryConfig : public UDataAsset
// {
// 	GENERATED_BODY()
//
// public:
// 	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
// 	TArray<FIntPoint> ContainerPositions;
//
// 	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
// 	TArray<FContainerDefaultInfo> ContainersConfig;
//
// #if WITH_EDITOR
// 	void InitializeDefaults();
// 	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
// #endif
// };
//
// #if WITH_EDITOR
// inline void UItemInventoryConfig::InitializeDefaults()
// {
// 	for (FContainerDefaultInfo& Config : ContainersConfig)
// 	{
// 		if (Config.ContainerType!=ESlotType::InventorySlot)
// 		{
// 			Config.ContainerSize={1,1};
// 		}
// 		if (auto AllNumber = Config.ContainerSize.X*Config.ContainerSize.Y)
// 		{
// 			Config.SlotInfo.Empty();
// 			for (int32 i=0;AllNumber>i;++i)
// 			{
// 				Config.SlotInfo.Emplace(FSlotInfo{Config.ContainerType,i});
// 			}
// 		}
// 		else
// 		{
// 			Config.SlotInfo.Empty();
// 		}
// 	}
// }
//
// inline void UItemInventoryConfig::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
// {
// 	Super::PostEditChangeProperty(PropertyChangedEvent);
//
// 	FName PropertyName = PropertyChangedEvent.GetMemberPropertyName();
//
// 	// 检查是否是ContainersConfig属性发生了改变
// 	if (PropertyName == GET_MEMBER_NAME_CHECKED(UItemInventoryConfig, ContainersConfig))
// 	{
// 		InitializeDefaults();
// 	}
// }
// #endif