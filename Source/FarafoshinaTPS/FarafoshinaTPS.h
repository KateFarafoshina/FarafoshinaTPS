// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "FarafoshinaTPS.generated.h"

/** Main log category used across the project */
DECLARE_LOG_CATEGORY_EXTERN(LogFarafoshinaTPS, Log, All);



/** HealthDelegates **/

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDeathSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealthChangedSignature, float, Health, float, HealthDelta);



UCLASS()
class FARAFOSHINATPS_API UFreeObject : public UObject
{
	GENERATED_BODY()

};