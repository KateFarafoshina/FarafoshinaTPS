// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "FarafoshinaTPSBaseCharacter.generated.h"



DECLARE_LOG_CATEGORY_EXTERN(LogFarafoshinaTPSBaseCharacter, Log, All);

UCLASS()
class FARAFOSHINATPS_API AFarafoshinaTPSBaseCharacter : public ACharacter
{
	GENERATED_BODY()


	// METHODS


public:

	AFarafoshinaTPSBaseCharacter();

	UFUNCTION(BlueprintCallable, BlueprintPure)
	const UTPSHealthComponent* GetHealthComponent() 
	{
		return HealthComponent;
	}

	virtual void PostInitializeComponents() override;

	UFUNCTION(BlueprintCallable)
	bool GetAimPoint(FHitResult& Hit, FVector& AimPoint, float TraceDistance) const;

	float PlayReloadAnimation();

protected:

	virtual void BeginPlay() override;

	UFUNCTION()
	virtual void OnDeath();

	UFUNCTION()
	void HealthChanged(float Health, float HealthDelta);

private:




	// PROPERTIES


public:	

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "TPS|Animation")
	UAnimMontage* ReloadAnimMontage;


protected:

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	class UTPSHealthComponent* HealthComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	class UTPSWeaponComponent* WeaponComponent;


};
