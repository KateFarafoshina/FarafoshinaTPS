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


protected:

	virtual void BeginPlay() override;

	UFUNCTION()
	virtual void OnDeath();

	UFUNCTION()
	void HealthChanged(float Health, float HealthDelta);



public:	



	// PROPERTIES

public:


protected:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	class UTPSHealthComponent* HealthComponent;


};
