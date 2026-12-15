// Fill out your copyright notice in the Description page of Project Settings.

#include "Engine/World.h"                   // GetWorld(): LineTraceSingleByChannel, SpawnActor, GetTimeSeconds
#include "Components/SkeletalMeshComponent.h" // GetSocketLocation
#include "Components/BarrelComponent.h"
#include "Weapons/Projectile.h"
#include "GameFramework/Character.h"
#include "GameFramework/PlayerController.h"
#include "AIController.h"



DEFINE_LOG_CATEGORY_STATIC(LogBarrel, All, All);

UBarrelComponent::UBarrelComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

}



void UBarrelComponent::BeginPlay()
{
	Super::BeginPlay();

    if (GetOwner())
    {
        // Владелец Barrel — актёр оружия (BP_AR4 и т.п.).
        // Находим его меш-компонент — именно тот, куда надет автомат из BP.
        WeaponMesh = GetOwner()->FindComponentByClass<USkeletalMeshComponent>();

        UE_LOG(LogBarrel, Warning, TEXT("WeaponMesh found: %s"),
            WeaponMesh ? *WeaponMesh->GetName() : TEXT("null"));
    }

}






//
bool UBarrelComponent::GetViewPoint(ACharacter* Shooter, FVector& OutViewLocation, FRotator& OutViewRotation) const
{
    if (!Shooter)
    {
        return false;
    }

    // Игрок: «лицо» — камера (работает и от первого, и от третьего лица)
    if (APlayerController* PC = Cast<APlayerController>(Shooter->GetController()))
    {
        PC->GetPlayerViewPoint(OutViewLocation, OutViewRotation);
        return true;
    }


    /////////////
    // Бот: камеры нет — «лицо» это контроль-поворот AI-контроллера
    if (AAIController* AIC = Cast<AAIController>(Shooter->GetController()))
    {
        AIC->GetActorEyesViewPoint(OutViewLocation, OutViewRotation);
        return true;
    }

    // Контроллера нет — прицельный поворот самого персонажа
    Shooter->GetActorEyesViewPoint(OutViewLocation, OutViewRotation);
    return true;

    ///////////////
}





//
bool UBarrelComponent::SpawnProjectile(ACharacter* Shooter)
{
    UE_LOG(LogBarrel, Warning, TEXT("SpawnProjectile called"));

    // --- Проверки на входе ---
    if (!Shooter || !ProjectileClass || !GetWorld() || !WeaponMesh)
    {
        UE_LOG(LogBarrel, Warning, TEXT("FAIL #1: Shooter=%s, Class=%s, WeaponMesh=%s"),
            Shooter ? *Shooter->GetName() : TEXT("null"),
            ProjectileClass ? *ProjectileClass->GetName() : TEXT("null"),
            WeaponMesh ? TEXT("valid") : TEXT("null"));
        return false;
    }

    // --- 1. Взгляд стреляющего: камера у игрока, глаза у бота ---
    FVector ViewLocation;
    FRotator ViewRotation;
    if (!GetViewPoint(Shooter, ViewLocation, ViewRotation))
    {
        UE_LOG(LogBarrel, Warning, TEXT("FAIL #2: GetViewPoint"));
        return false;
    }

    // --- 2. Точка прицеливания: трассировка из точки взгляда ---
    FHitResult Hit;
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(Shooter);

    const FVector TraceEnd = ViewLocation + ViewRotation.Vector() * TraceDistance;
    FVector AimPoint = TraceEnd;

    if (GetWorld()->LineTraceSingleByChannel(Hit, ViewLocation, TraceEnd, ECC_Visibility, Params))
    {
        AimPoint = Hit.Location;
    }

    // --- 3. Дуло: сокет на меше конкретного оружия ---
    const FVector MuzzleLocation = WeaponMesh->GetSocketLocation(MuzzleSocketName);

    // --- 4. Направление: из дула в точку прицеливания ---
    FVector ShotDirection = (AimPoint - MuzzleLocation).GetSafeNormal();
    if (ShotDirection.IsNearlyZero())
    {
        ShotDirection = ViewRotation.Vector();
    }

    // --- 5. Спавн: класс из BP, спаун в C++ ---
    FActorSpawnParameters SpawnParams;
    SpawnParams.Owner = Shooter;
    SpawnParams.Instigator = Shooter;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    AProjectile* Projectile = GetWorld()->SpawnActor<AProjectile>(
        ProjectileClass, MuzzleLocation, ShotDirection.Rotation(), SpawnParams);

    if (!Projectile)
    {
        UE_LOG(LogBarrel, Warning, TEXT("FAIL #3: SpawnActor returned null"));
        return false;
    }


    Projectile->SetShotDirection(ShotDirection);
    UE_LOG(LogBarrel, Warning, TEXT("SpawnProjectile OK"));
    return true;
};