// Copyright (c) Ideality Century, Inc. All Rights Reserved.
// Author: PCirno

#pragma once

// #include "ProbabilitySystemEnumLibrary.generated.h"


//
// UENUM(BlueprintType)
// enum class EJItemState : uint8
// {
// 	EIS_OnGround UMETA(Displayname = "掉落物"),
// 	EIS_Equipped UMETA(Displayname = "装备中"),
// 	EIS_OnContainer UMETA(Displayname = "容器中"),
// };
//
// UENUM(BlueprintType)
// enum class EFireMode : uint8
// {
// 	FM_Automatic UMETA(Displayname = "全自动"),
// 	FM_Semi UMETA(Displayname = "半自动"),
// 	FM_Burst UMETA(Displayname = "三连发"),
// };
//
// UENUM(BlueprintType)
// enum class EStopReason : uint8
// {
// 	ESR_None UMETA(Displayname = "正常关闭"),
// 	ESR_Moved UMETA(Displayname = "物品被移动"),
// 	ESR_Finish UMETA(Displayname = "物品搜索完成")
// };
//
// UENUM(BlueprintType)
// enum class ESlotType : uint8
// {
// 	None UMETA(DisplayName="None_掉落物"),
// 	InventorySlot UMETA(DisplayName="IS_背包格子"),
//
// 	CharacterSlot_MainWeapon UMETA(DisplayName="CS_主武器槽"),
// 	CharacterSlot_SecondaryWeapon UMETA(DisplayName="CS_副武器槽"),
// 	CharacterSlot_PistolWeapon UMETA(DisplayName="CS_手枪槽"),
// 	CharacterSlot_MeleeWeapon UMETA(DisplayName="CS_近战武器槽"),
// 	CharacterSlot_ShortcutBar1 UMETA(DisplayName="CS_快捷栏1"),
// 	CharacterSlot_ShortcutBar2 UMETA(DisplayName="CS_快捷栏2"),
// 	CharacterSlot_ShortcutBar3 UMETA(DisplayName="CS_快捷栏3"),
// 	CharacterSlot_ShortcutBar4 UMETA(DisplayName="CS_快捷栏4"),
// 	/*安全箱*/
// 	CharacterSlot_Safe UMETA(DisplayName="CS_安全箱"),
// 	
// 	Cloth_Head UMETA(DisplayName="Cloth_头"),
// 	Cloth_Eye UMETA(DisplayName="Cloth_眼镜"),
// 	Cloth_Hand UMETA(DisplayName="Cloth_手"),
// 	Cloth_Torso UMETA(DisplayName="Cloth_躯干"),
// 	Cloth_Chest UMETA(DisplayName="Cloth_胸部"),
// 	Cloth_Back UMETA(DisplayName="Cloth_背部"),
// 	Cloth_Bottom UMETA(DisplayName="Cloth_下装"),
// 	Cloth_Leg UMETA(DisplayName="Cloth_腿部"),
// 	Cloth_Foot UMETA(DisplayName="Cloth_脚部"),
//
// 	WeaponModified_Sight UMETA(DisplayName="WM_瞄具"),
// 	WeaponModified_IronSight UMETA(DisplayName="WM_机瞄"),
// 	WeaponModified_Grip UMETA(DisplayName="WM_握把"),
// 	WeaponModified_HandGuard UMETA(DisplayName="WM_护木"),
// 	WeaponModified_Magazine UMETA(DisplayName="WM_弹匣"),
// 	WeaponModified_Muzzle UMETA(DisplayName="WM_枪口"),
// 	WeaponModified_Stock UMETA(DisplayName="WM_枪托"),
// 	WeaponModified_RailUpper UMETA(DisplayName="WM_导轨上侧"), 
// 	WeaponModified_RailLeft UMETA(DisplayName="WM_导轨左侧"), 
// 	WeaponModified_RailRight UMETA(DisplayName="WM_导轨右侧"), 
// 	WeaponModified_RailDown UMETA(DisplayName="WM_导轨下侧"), 
//
// 	Other UMETA(DisplayName="O_其他")
// };
//
// /**
//  * 物品品质枚举
//  */
// UENUM(BlueprintType)
// enum class EContainerRule : uint8
// {
// 	AllowNested UMETA(Displayname = "允许嵌套"),
// 	EmptyAllowNested UMETA(Displayname = "空容器可嵌套"),
// 	DontAllowNested UMETA(Displayname = "不允许嵌套"),
// };
//
// /**
//  * 物品品质枚举
//  */
// UENUM(BlueprintType)
// enum class EQualityType : uint8
// {
// 	White UMETA(Displayname = "白"),/*白*/
// 	Green UMETA(Displayname = "绿"),/*绿*/
// 	Blue UMETA(Displayname = "蓝"),/*蓝*/
// 	Purple UMETA(Displayname = "紫"),/*紫*/
// 	Gold UMETA(Displayname = "金"),/*金*/
// 	Red UMETA(Displayname = "红"),/*红*/
// };
//
// // UENUM(BlueprintType)
// // enum class EItemState : uint8
// // {
// // 	EIS_InInventory UMETA(Displayname = "已拾取"),
// // 	EIS_Equipped UMETA(Displayname = "装备"),
// // 	EIS_Dropped UMETA(Displayname = "丢弃"),
// // 	EIS_MAX UMETA(Displayname = "MAX")
// // };
//
// USTRUCT(BlueprintType)
// struct FItemPhysical
// {
// 	GENERATED_BODY()
//
// public:
// 	// 碰撞预设
// 	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(DisplayName="Collision Profile Name"))
// 	FCollisionProfileName CollisionProfileName;
//
// 	// If true，将模拟物理
// 	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(DisplayName="Simulate Physics"))
// 	bool SimulatePhysics;
//
// 	// If true，将投射阴影
// 	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(DisplayName="Cast Shadow", MakeStructureDefaultValue="True"))
// 	bool CastShadow;
//
// 	// If true, 组件将可见
// 	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(DisplayName="Visible", MakeStructureDefaultValue="True"))
// 	bool Visible;
//
// 	// If true, 该组件将隐藏在游戏中
// 	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(DisplayName="Hidden In Game"))
// 	bool HiddenInGame;
//
// 	// If true, 该组件接收贴花
// 	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(DisplayName="Receives Decals"))
// 	bool ReceivesDecals;
//
// 	// If true, 该组件渲染自定义深度
// 	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(DisplayName="Render Custom Depth"))
// 	bool RenderCustomDepth;
// };
