// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Projectile.generated.h"

class USphereComponent;
class UProjectileMovementComponent;
class UStaticMesh;
class UStaticMeshComponent;
UCLASS()
class FARAFOSHINATPS_API AProjectile : public AActor
{
	GENERATED_BODY()
	
    //** METHODS **//


public:	
	AProjectile();


    void SetShotDirection(const FVector& Direction);
    
    

private:
   
protected:
	virtual void BeginPlay() override;

    UFUNCTION()
    void OnProjectileHit(UPrimitiveComponent* HitComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

public:	





    //** PROPERTIES **//



public:
    


protected:


    // —ам компонент Ч создаЄтс€ в конструкторе C++
    UPROPERTY(VisibleAnywhere, Category = "TPS|Components")
    UStaticMeshComponent* MeshComponent;

    // ј вот ассет Ч выбираетс€ в BP
    UPROPERTY(EditDefaultsOnly, Category = "TPS|Visual")
    UStaticMesh* ProjectileMesh;


    UPROPERTY(VisibleAnywhere, Category = "TPS|Components")
    USphereComponent* CollisionComponent;

    UPROPERTY(VisibleAnywhere, Category = "TPS|Components")
    UProjectileMovementComponent* MovementComponent;

    UPROPERTY(EditDefaultsOnly, Category = "TPS|Shooting")
    float Damage = 10.f;

    UPROPERTY(EditDefaultsOnly, Category = "TPS|Shooting")
    float ShotSpeed = 3000.f;


private:

    FVector ShotDirection = FVector::ZeroVector;

};
