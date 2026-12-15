// Fill out your copyright notice in the Description page of Project Settings.
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Weapons/Projectile.h"
#include "DrawDebugHelpers.h"

DEFINE_LOG_CATEGORY_STATIC(LogProjectile, All, All);

AProjectile::AProjectile()
{
	PrimaryActorTick.bCanEverTick = false;

    CollisionComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
    CollisionComponent->InitSphereRadius(15.f);
    CollisionComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    CollisionComponent->SetCollisionResponseToAllChannels(ECR_Block);
    CollisionComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore); // не задеваем персонажей при вылете
    RootComponent = CollisionComponent;

    MovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("MovementComponent"));
    MovementComponent->SetUpdatedComponent(CollisionComponent); // <- явно: двигаем именно сферу
    MovementComponent->ProjectileGravityScale = 0.f;
    MovementComponent->InitialSpeed = ShotSpeed;
    MovementComponent->MaxSpeed = ShotSpeed; // <- тоже важно: по умолчанию MaxSpeed может ограничивать

    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
    MeshComponent->SetupAttachment(CollisionComponent);
    MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision); // коллизию держит только сфера
    MeshComponent->SetGenerateOverlapEvents(false);
}




void AProjectile::BeginPlay()
{
	Super::BeginPlay();

    // Если меш задан в BP — применяем его к компоненту
    if (ProjectileMesh)
    {
        MeshComponent->SetStaticMesh(ProjectileMesh);
    }

    UE_LOG(LogProjectile, Warning, TEXT("Projectile spawned at %s"), *GetActorLocation().ToString());
    
    if (AActor* Shooter = GetOwner())
    {
        CollisionComponent->MoveIgnoreActors.Add(Shooter);
    }

    CollisionComponent->OnComponentHit.AddDynamic(this, &AProjectile::OnProjectileHit);
    //MovementComponent->Velocity = ShotDirection * ShotSpeed; // полёт по направлению от BarrelComponent


}

void AProjectile::OnProjectileHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{

    if (!GetWorld()) return;

    if (OtherActor && OtherActor != this && OtherActor != GetOwner())
    {
        UGameplayStatics::ApplyDamage(OtherActor, Damage, nullptr, this, nullptr);
    }

    UE_LOG(LogProjectile, Warning, TEXT("Spawn Projectile"));


    UE_LOG(LogProjectile, Warning, TEXT("HIT: HitPos=%s, StartPos was logged earlier"),
        *Hit.Location.ToString());
    Destroy(); // снаряд одноразовый

}


void AProjectile::SetShotDirection(const FVector& Direction)
{
    ShotDirection = Direction;

    if (!MovementComponent)
    {
        UE_LOG(LogProjectile, Warning, TEXT("SetShotDirection: MovementComponent is null"));
        return;
    }

    if (MovementComponent)
    {
        MovementComponent->Velocity = Direction * ShotSpeed;
        MovementComponent->InitialSpeed = ShotSpeed;
        MovementComponent->MaxSpeed = ShotSpeed;
    }

    // Если компонент почему-то не активен — запускаем вручную
    if (!MovementComponent->IsActive())
    {
        MovementComponent->Activate();
    }

    UE_LOG(LogProjectile, Warning, TEXT("SetShotDirection: dir=%s, speed=%.0f, active=%i, vel=%s"),
        *Direction.ToString(),
        ShotSpeed,
        MovementComponent->IsActive() ? 1 : 0,
        *MovementComponent->Velocity.ToString());

    // Лог: откуда стартовал
    UE_LOG(LogProjectile, Warning, TEXT("SET DIRECTION: StartPos=%s, Dir=%s, Speed=%.0f, Vel=%s"),
        *GetActorLocation().ToString(),
        *Direction.ToString(),
        ShotSpeed,
        *MovementComponent->Velocity.ToString());
    //const FVector EndPoint = GetActorLocation() + Direction * 200.f;
   // DrawDebugLine(GetWorld(), GetActorLocation(), EndPoint, FColor::Blue, false, 3.0f, 0, 2.0f);
}


