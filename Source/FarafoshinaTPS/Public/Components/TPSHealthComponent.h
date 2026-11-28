// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FarafoshinaTPS.h"
#include "TPSHealthComponent.generated.h"


DECLARE_LOG_CATEGORY_EXTERN(logTPSHealthComponent, All, All)


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class FARAFOSHINATPS_API UTPSHealthComponent : public UActorComponent
{
	GENERATED_BODY()

	/** METHODS **/

public:	
	// Sets default values for this component's properties
	UTPSHealthComponent();


	UFUNCTION()
	void HealActor(float HealthToAdd);


protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	UFUNCTION (BlueprintCallable, BlueprintPure)
	float GetHealth() 
	{
		return Health;
	}

	UFUNCTION ()
	void GetDamage(AActor* DamagedActor, float BaseDamage, const class UDamageType*
				   DamageType, AController* EventInstigator, AActor* DamageCauser);

	UFUNCTION()
	void SetHealth(float NewHealth);

	UFUNCTION()
	bool IsDead() const {
		return FMath::IsNearlyZero(Health);
	}

		/** PROPERTIES **/


public:

	UPROPERTY (BlueprintReadWrite)
	float MaxHealth = 100.0f;

	FOnHealthChangedSignature OnHealthChanged;

	FOnDeathSignature OnDeath;

private:

	float Health = 0.0f;

};
