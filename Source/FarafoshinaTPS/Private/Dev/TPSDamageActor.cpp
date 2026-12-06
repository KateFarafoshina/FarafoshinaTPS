// Fill out your copyright notice in the Description page of Project Settings.


#include "Dev/TPSDamageActor.h"
#include "Kismet/GameplayStatics.h"

ATPSDamageActor::ATPSDamageActor()
{
	PrimaryActorTick.bCanEverTick = true;

}

// 
void ATPSDamageActor::BeginPlay()
{
	Super::BeginPlay();
	
}

// 
void ATPSDamageActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	DrawDebugSphere(GetWorld(), GetActorLocation(), DamageRadius, Segments, FColor::Red);
	UGameplayStatics::ApplyRadialDamage(GetWorld(), BaseDamage, GetActorLocation(), DamageRadius, DamageType, {},
										this, nullptr, bDoFullDamage, 
										ECollisionChannel::ECC_Visibility);
}
