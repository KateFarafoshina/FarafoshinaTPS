// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/TPSHealthComponent.h"

DEFINE_LOG_CATEGORY(logTPSHealthComponent)


// Sets default values for this component's properties
UTPSHealthComponent::UTPSHealthComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

}



// Called when the game starts
void UTPSHealthComponent::BeginPlay()
{
	Super::BeginPlay();
	
	AActor* Owner = GetOwner();

	if (Owner) {
		Owner->OnTakeAnyDamage.AddDynamic(this, &UTPSHealthComponent::GetDamage);
	}

}
void UTPSHealthComponent::GetDamage(AActor* DamagedActor, float BaseDamage,const class UDamageType* 
									DamageType, AController* EventInstigator, AActor* DamageCauser)
{
	if (BaseDamage <= 0.0f || IsDead()) {
		return;
	}

	float lNewHealth = Health - BaseDamage;

	SetHealth(lNewHealth);

	if (IsDead()) 
	{
		OnDeath.Broadcast();
	}

}

void UTPSHealthComponent::SetHealth(float NewHealth)
{
	float lUpdatedHealth = FMath::Clamp(NewHealth, 0.0f, MaxHealth);
	float lHealthDelta = lUpdatedHealth - Health;

	Health = lUpdatedHealth;

	OnHealthChanged.Broadcast(Health, lHealthDelta);
}


void UTPSHealthComponent::HealActor(float HealthToAdd)
{
	float lUpdatedHealth = FMath::Clamp(HealthToAdd, 0.0f, MaxHealth);
	float lHealthDelta = lUpdatedHealth + Health;
	lHealthDelta = FMath::Clamp(lHealthDelta, HealthToAdd, MaxHealth);


	Health = lHealthDelta;

	OnHealthChanged.Broadcast(Health, lHealthDelta);
}
