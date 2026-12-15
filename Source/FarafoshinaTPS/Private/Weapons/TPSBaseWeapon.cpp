// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapons/TPSBaseWeapon.h"
#include "Player/FarafoshinaTPSBaseCharacter.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Components/BarrelComponent.h"


DEFINE_LOG_CATEGORY_STATIC(LogTPSBaseWeapon, All, All);


ATPSBaseWeapon::ATPSBaseWeapon()
{
	PrimaryActorTick.bCanEverTick = false;

	WeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>("WeaponMesh");
	SetRootComponent(WeaponMesh);

	Barrel = CreateDefaultSubobject<UBarrelComponent>(TEXT("Barrel"));
}

void ATPSBaseWeapon::BeginPlay()
{
	Super::BeginPlay();

	check(WeaponMesh);

	CurrentAmmo = DefaultAmmo;
}

void ATPSBaseWeapon::StartFire()
{
	if (!bIsReloadingInProgress)
	{
		GetWorldTimerManager().SetTimer(ShotTimerHandle, this, &ATPSBaseWeapon::MakeShot, TimeBetweenShots, true, 0.0f);
	}

	//UE_LOG(LogTPSBaseWeapon, Warning, TEXT("TRA-TA-TA"))
	//SpawnProjectile();
}

void ATPSBaseWeapon::StopFire()
{
	GetWorldTimerManager().ClearTimer(ShotTimerHandle);
	
	//UE_LOG(LogTPSBaseWeapon, Warning, TEXT("STOP TRA-TA-TA"))
}

void ATPSBaseWeapon::Reload()
{

	if (CurrentAmmo.Clips == 0)
	{
		return;
	}

	if (CurrentAmmo.Bullets == DefaultAmmo.Bullets)
	{
		return;
	}

	// Get Character
	const  auto lBaseCharacter = Cast<AFarafoshinaTPSBaseCharacter>(GetOwner());
	if (!lBaseCharacter)
	{
		return;
	}

	float lReloadAnimTime = lBaseCharacter->PlayReloadAnimation();
		bIsReloadingInProgress = true;


	GetWorldTimerManager().SetTimer(ReloadTimerHandle, this, &ATPSBaseWeapon::IsReloading, 1.0f, false, lReloadAnimTime);
	//UE_LOG(LogTPSBaseWeapon, Warning, TEXT("RELOADING"))

	CurrentAmmo.Clips--;
	CurrentAmmo.Bullets = DefaultAmmo.Bullets;

}

void ATPSBaseWeapon::MakeShot()
{


	UE_LOG(LogTPSBaseWeapon, Warning, TEXT("MakeShot called"));
	FVector lTraceStart, lTraceEnd;
	

	//Shooting from TraceData
	GetTraceData(lTraceStart, lTraceEnd);
	FHitResult lHitResult;
	MakeHit(lHitResult, lTraceStart, lTraceEnd);

	const auto Character = Cast<ACharacter>(GetOwner());
	if (!Character || !Barrel)
	{
		return;
	}

	Barrel->SpawnProjectile(Character);

	UKismetSystemLibrary::DrawDebugLine(GetWorld(), lTraceStart, lTraceEnd, FLinearColor::Red, 1.0f, 1.0f);




	//Shooting from Create Actor Projectile
	//FRotator DeltaRotator;
	//CreateProjectile(lTraceStart, lTraceEnd, DeltaRotator);


	DecreaseAmmo();




	UE_LOG(LogTPSBaseWeapon, Warning, TEXT("TRA-TA-TA"))
}

void ATPSBaseWeapon::GetTraceData(FVector& TraceStart, FVector& TraceEnd) const
{
	// Get Character
	const  auto lBaseCharacter = Cast<AFarafoshinaTPSBaseCharacter>(GetOwner());
	if (!lBaseCharacter)
	{
		return;
	}


	FHitResult lHit;
	FVector lAimPoint;


	//Get Player View Rotation
	if (!lBaseCharacter->GetAimPoint(lHit, lAimPoint, TraceDistance))
	{
		return;
	}

	TraceStart = WeaponMesh->GetSocketLocation(MuzzleSocketName);

	FVector lShotDirection = (lAimPoint - TraceStart).GetSafeNormal();

	if (lShotDirection.IsNearlyZero())
	{
		lShotDirection = lBaseCharacter->GetBaseAimRotation().Vector();
	}

	TraceEnd = TraceStart + lShotDirection * TraceDistance;

}



//void ATPSBaseWeapon::CreateProjectile(FVector TraceStart, FVector TraceEnd, FRotator lDeltaRotator)
//{
//
//
//}

void ATPSBaseWeapon::IsReloading()
{
	bIsReloadingInProgress = !bIsReloadingInProgress;
	// UE_LOG(LogTPSBaseWeapon, Warning, TEXT("RELOADING"))
}



void ATPSBaseWeapon::DecreaseAmmo()
{
	CurrentAmmo.Bullets--;
	if (CurrentAmmo.Bullets == 0)
	{
		StopFire();
		Reload();
	}
}



void ATPSBaseWeapon::MakeHit(FHitResult& HitResult, const FVector& TraceStart, const FVector& TraceEnd)
{
	if (GetWorld())
	{
		return;
	}

	FCollisionQueryParams lParams;
	lParams.AddIgnoredActor(GetOwner());

	GetWorld()->LineTraceSingleByChannel(HitResult, TraceStart, TraceEnd, ECollisionChannel::ECC_Visibility, lParams);

	UGameplayStatics::ApplyDamage(HitResult.GetActor(), 10.0f, nullptr, this, DamageType);
}



