// Copyright (c) Ideality Century, Inc. All Rights Reserved.
// Author: PCirno

#pragma once

#include "ProbabilitySystemEnumLibrary.h"
#include "ProbabilitySystemStructLibrary.h"
#include "Kismet/BlueprintFunctionLibrary.h"

#include "ProbabilitySystemFunctionLibrary.generated.h"

//
// UCLASS()
// class JINVENTORYSYSTEM_API UInventoryBlueprintFunctionLibrary : public UBlueprintFunctionLibrary
// {
// 	GENERATED_BODY()
//
// public:
// 	UFUNCTION(BlueprintCallable, BlueprintPure)
// 	static const UItemStaticData* GetItemStaticData(TSubclassOf<UItemStaticData> ItemDataClass);
//
// 	UFUNCTION(BlueprintCallable, BlueprintPure)
// 	static UItemDynamicData* NewItemDynamicData(TSubclassOf<UItemDynamicData> ItemDynamicDataClass);
//
// 	UFUNCTION(BlueprintCallable, BlueprintPure)
// 	static FIntPoint SelectSize(ESlotType Type,const FIntPoint& Size);
//
// 	UFUNCTION(BlueprintCallable, BlueprintPure)
// 	static FIntPoint RotatedSize(const FIntPoint& Size, bool Rotated);
//
// 	UFUNCTION(BlueprintCallable, BlueprintPure)
// 	static bool IsInventorySlot(ESlotType Type);
//
// 	// UFUNCTION(BlueprintCallable, BlueprintPure)
// 	// static TMap<UContainer*,FSlotSearchData> AnalyzeItemSearchInfo(const TArray<FSlotSearchPairsWithContainer>& SearchPairs);
//
// 	UFUNCTION(BlueprintCallable, BlueprintPure)
// 	static bool IsSlotSupported(const UItemInstance* Item, const UContainer* Slot);
//
// 	UFUNCTION(BlueprintCallable, BlueprintPure)
// 	static FIntPoint SlotIDToPoint(const int32& SlotID, const FIntPoint& ContainerSize);
//
// 	UFUNCTION(BlueprintCallable, BlueprintPure)
// 	static int32 PointToSlotID(const FIntPoint& Point, const FIntPoint& ContainerSize);
//
// 	UFUNCTION(BlueprintCallable, BlueprintPure)
// 	static TArray<FIntPoint> GetItemSlotsPoint(const FIntPoint& StartPoint, const FIntPoint& ItemSize);
//
// 	static bool CanAddInsideBase(UItemInstance* SourceItem, int32 bOverrideAmount, bool bOverrideRotated, UContainer* TargetContainer, int32 TargetSlotID);
//
// 	UFUNCTION(BlueprintCallable)
// 	static bool CanDropToSlotBase(UContainer* SourceContainer, UItemInstance* SourceItem, int32 bOverrideAmount, bool bOverrideRotated, UContainer* TargetContainer, int32 TargetSlotID);
//
// 	UFUNCTION(BlueprintCallable)
// 	static bool AreContainersEmpty(TArray<UContainer*> Containers);
//
// 	UFUNCTION(BlueprintCallable)
// 	static bool AreContainersOnlySlots(TArray<UContainer*> Containers);
//
// 	UFUNCTION(BlueprintCallable, BlueprintPure)
// 	static FVector GetRuntimeVectorCurveValue(FRuntimeVectorCurve Curve,float InValue);
//
// 	UFUNCTION(BlueprintCallable, BlueprintPure)
// 	static float GetRuntimeFloatCurveValue(FRuntimeFloatCurve Curve, float InValue);
//
// 	UFUNCTION(BlueprintCallable, meta=(WorldContext="WorldContextObject"))
// 	static UItemInstance* CreateItemInstance(UObject* WorldContextObject,TSubclassOf<UItemStaticData> ItemDataClass);
//
// 	UFUNCTION(BlueprintCallable, meta=(WorldContext="WorldContextObject"))
// 	static UItemInstance* CreateItemInstanceByOuter(UObject* WorldContextObject, TSubclassOf<UItemStaticData> ItemDataClass, UObject* Outer);
//
// 	UFUNCTION(BlueprintCallable, meta=(WorldContext="WorldContextObject"))
// 	static UItemInstance* CopyItemInstance(UObject* WorldContextObject,UItemInstance* InItemInstance);
// };
