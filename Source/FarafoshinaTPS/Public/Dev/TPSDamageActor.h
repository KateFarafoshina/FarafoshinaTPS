// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TPSDamageActor.generated.h"

UCLASS()
class FARAFOSHINATPS_API ATPSDamageActor : public AActor
{
	GENERATED_BODY()
	
public:	
	ATPSDamageActor();


	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;

	int32 Segments = 12;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float BaseDamage = 10.0f;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float DamageRadius = 500.0f;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TSubclassOf<class UDamageType> DamageType;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	bool bDoFullDamage = false;

};
