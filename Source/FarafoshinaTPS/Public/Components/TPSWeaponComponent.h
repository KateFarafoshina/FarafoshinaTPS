// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TPSWeaponComponent.generated.h"

class ATPSBaseWeapon;
class AFarafoshinaTPSBaseCharacter;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class FARAFOSHINATPS_API UTPSWeaponComponent : public UActorComponent
{
	GENERATED_BODY()


	//** METHODS **//
public:	
	UTPSWeaponComponent();

	UFUNCTION(BlueprintCallable)
	void StartFire();

	UFUNCTION()
	void StopFire();

	UFUNCTION()
	void Reload();

	UFUNCTION(BlueprintCallable)
	void NextWeapon();

	UFUNCTION()
	void EquipWeapon(int32 WeaponIndex);

	void InitWeaponComponent();

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void AttachWeaponToSocket(ATPSBaseWeapon* WeaponToEquip, bool bToEquip);

private:	
	
	UFUNCTION()
	void SpawnWeapon();



	//** PROPERTIES **//


public:

	UPROPERTY(BlueprintReadOnly)
	ATPSBaseWeapon* CurrentWeapon = nullptr;

protected:

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "TPS")
	TArray<TSubclassOf<ATPSBaseWeapon>> WeaponClasses;

	UPROPERTY(BlueprintReadOnly)
	TArray<ATPSBaseWeapon*> Weapons;

	UPROPERTY(VisibleAnywhere)
	int32 CurrentWeaponIndex = 0;

	UPROPERTY(BlueprintReadOnly)
	AActor* Owner;

	UPROPERTY(EditDefaultsOnly)
	FName WeaponSocketName;


private:


};
