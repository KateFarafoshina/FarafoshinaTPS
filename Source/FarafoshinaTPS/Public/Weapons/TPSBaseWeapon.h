// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FarafoshinaTPS.h"
#include "Components/BarrelComponent.h"

#include "TPSBaseWeapon.generated.h"
UCLASS()
class FARAFOSHINATPS_API ATPSBaseWeapon : public AActor
{
	GENERATED_BODY()
	


	//** METHODS **//

public:	
	ATPSBaseWeapon();

	// From Input
	void StartFire();
	void StopFire();
	void Reload();

	void MakeShot();
	void GetTraceData(FVector& TraceStart, FVector& TraceEnd) const;
	
	//UFUNCTION(BlueprintImplementableEvent)
	//void CreateProjectile( FVector TraceStart, FVector TraceEnd, FRotator lDeltaRotator);
	
	void IsReloading();
	void DecreaseAmmo();


	void MakeHit(FHitResult& HitResult, const FVector& TraceStart, const FVector& lTraceEnd);

protected:
	
private:	

	virtual void BeginPlay() override;





	//** PROPERTIES **//


public:

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	EWeaponType WeaponType;


protected:

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "TPS|Components")
	USkeletalMeshComponent* WeaponMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FTimerHandle ShotTimerHandle;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FTimerHandle ReloadTimerHandle;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "TPS|Weapon")
	float TimeBetweenShots = 0.3f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "TPS|Weapon")
	float TraceDistance = 1500.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "TPS|Weapon")
	FName MuzzleSocketName = "Muzzle";

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "TPS|Weapon")
	TSubclassOf<UDamageType> DamageType;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "TPS|Weapon")
	FAmmoData DefaultAmmo{30,3};

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UBarrelComponent* Barrel;
private:

	FAmmoData CurrentAmmo;

	bool bIsReloadingInProgress = false;
};
