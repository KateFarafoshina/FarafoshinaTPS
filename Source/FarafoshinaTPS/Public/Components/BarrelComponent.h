// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BarrelComponent.generated.h"

class ACharacter;
class AProjectile;
class USkeletalMeshComponent;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class FARAFOSHINATPS_API UBarrelComponent : public UActorComponent
{
	GENERATED_BODY()


	//** METHODS **//
public:	

	UBarrelComponent();


	UFUNCTION(BlueprintCallable, Category = "Shooting")
	bool SpawnProjectile(ACharacter* Shooter);


protected:

	virtual void BeginPlay() override;

private:	
    bool GetViewPoint(ACharacter* Shooter, FVector& OutViewLocation, FRotator& OutViewRotation) const;

	//** PROPERTIES **//


public:


protected:

    //  ласс снар€да Ч заполн€етс€ в BP оружи€ (BP_AR4)
    UPROPERTY(EditDefaultsOnly, Category = "Shooting")
    TSubclassOf<AProjectile> ProjectileClass;

    // »м€ сокета дула на меше оружи€
    UPROPERTY(EditDefaultsOnly, Category = "Shooting")
    FName MuzzleSocketName = "Muzzle";

    // ћеш-компонент оружи€ Ч находитс€ автоматически в BeginPlay
    UPROPERTY()
    TObjectPtr<USkeletalMeshComponent> WeaponMesh;

    UPROPERTY(EditDefaultsOnly, Category = "Shooting")
    float TraceDistance = 1500.f;

    UPROPERTY(EditDefaultsOnly, Category = "Shooting")
    float ShotDamage = 10.f;

    UPROPERTY(EditDefaultsOnly, Category = "Shooting")
    float ShotSpeed = 3000.f;

private:
		
};
