// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "FarafoshinaTPS.generated.h"

/** Main log category used across the project */
DECLARE_LOG_CATEGORY_EXTERN(LogFarafoshinaTPS, Log, All);



/** HealthDelegates **/

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDeathSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealthChangedSignature, float, Health, float, HealthDelta);


UENUM(BlueprintType)
enum  class EWeaponType : uint8
{
	None,
	Pistol,
	Rifle,
	GrenadeLauncher,
	Knife,

};

USTRUCT(BlueprintType)
struct FAmmoData
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "TPS|Weapon")
	int32 Bullets;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "TPS|Weapon")
	int32 Clips;
};

UCLASS()
class FARAFOSHINATPS_API UFreeObject : public UObject
{
	GENERATED_BODY()

};