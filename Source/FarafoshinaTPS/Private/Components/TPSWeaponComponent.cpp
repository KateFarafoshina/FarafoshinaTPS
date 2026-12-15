// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/TPSWeaponComponent.h"
#include "Weapons/TPSBaseWeapon.h"
#include "Player/FarafoshinaTPSBaseCharacter.h"
#include "FarafoshinaTPS.h"

DEFINE_LOG_CATEGORY_STATIC(LogTPSWeaponComponent, Log, All);


UTPSWeaponComponent::UTPSWeaponComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

}

void UTPSWeaponComponent::BeginPlay()
{
	Super::BeginPlay();

}



void UTPSWeaponComponent::InitWeaponComponent() 
{
	Owner = Cast<AActor>(GetOwner());
	if (!Owner) {
		UE_LOG(LogTPSWeaponComponent, Warning, TEXT("TPSWeaponComponent -> BeginPlay -> No Valid Owner"));
		return;
	}

	Weapons.Empty();
	CurrentWeapon = nullptr;

	SpawnWeapon();

	if (Weapons.IsEmpty())
	{
		return;
	}

	EquipWeapon(CurrentWeaponIndex);

	UE_LOG(LogTPSWeaponComponent, Warning, TEXT("TPSWeaponComponent -> InitWeaponComponent -> WeaponComponent was successful  initialized."));

	
}


void UTPSWeaponComponent::AttachWeaponToSocket(ATPSBaseWeapon* WeaponToEquip, bool bToEquip)
{
	if (!WeaponToEquip)
	{
		return;
	}

	auto lCharacter = Cast<AFarafoshinaTPSBaseCharacter>(Owner);

	if (!lCharacter)
	{
		return;
	}

	auto lCharacterMesh = lCharacter->GetMesh();

	if (!lCharacter) 
	{
		return;
	}

	FAttachmentTransformRules lAttachmentRules(EAttachmentRule::SnapToTarget, true);

	if (!bToEquip) {

		EWeaponType lType = WeaponToEquip->WeaponType;


		switch (lType)
		{
			case EWeaponType::None:
				UE_LOG(LogTPSWeaponComponent, Warning, TEXT("TPSWeaponComponent -> AttachWeaponToSocket -> WeaponType is not correct"));
				break;
			case EWeaponType::Pistol:
				WeaponSocketName = "PistolArmorySocket";
				break;
			case EWeaponType::Rifle:
				WeaponSocketName = "RifleArmorySocket";
				break;
			case EWeaponType::GrenadeLauncher:
				WeaponSocketName = "GrenadeArmorySocket";
				break;
			case EWeaponType::Knife:
				WeaponSocketName = "KnifeArmorySocket";
				break;
			default:
				break;

		}

		WeaponToEquip->AttachToComponent(lCharacterMesh, lAttachmentRules, WeaponSocketName);
	}
	else 
	{
		WeaponToEquip->AttachToComponent(lCharacterMesh, lAttachmentRules, "WeaponEquipSocket");
	}
	
		
}

void UTPSWeaponComponent::SpawnWeapon()
{
	if (!GetWorld())
	{
		return;
	}
	for (auto lWeaponClass : WeaponClasses) 
	{
		if (!lWeaponClass)
		{
			continue;
		}
		ATPSBaseWeapon* lSpawnedWeapon = GetWorld()->SpawnActor<ATPSBaseWeapon>(lWeaponClass);

		if (!lSpawnedWeapon)
		{
			continue;
		}

		lSpawnedWeapon->SetOwner(Owner);
		AttachWeaponToSocket(lSpawnedWeapon,false);
		Weapons.Add(lSpawnedWeapon);
	}

}

void UTPSWeaponComponent::StartFire()
{
	if (CurrentWeapon) 
	{
		CurrentWeapon->StartFire();
	}
}

void UTPSWeaponComponent::StopFire()
{
	if (CurrentWeapon)
	{
		CurrentWeapon->StopFire();
	}
}

void UTPSWeaponComponent::Reload()
{
	if (CurrentWeapon)
	{
		CurrentWeapon->Reload();
	}
}

void UTPSWeaponComponent::NextWeapon()
{
	if (Weapons.IsEmpty())
		return;

	CurrentWeaponIndex = (CurrentWeaponIndex + 1) %
		Weapons.Num();
	EquipWeapon(CurrentWeaponIndex);
}

void UTPSWeaponComponent::EquipWeapon(int32 WeaponIndex)
{
	if (Weapons.IsEmpty() || !Weapons.IsValidIndex(WeaponIndex))
	{
		return;
	}

	ATPSBaseWeapon* lNewWeapon = Weapons[WeaponIndex];
	
	if (!IsValid(lNewWeapon))
		return;

	if (IsValid(CurrentWeapon) && CurrentWeapon != lNewWeapon) {
		CurrentWeapon->StopFire();
		AttachWeaponToSocket(CurrentWeapon,false);
	}

	CurrentWeapon = lNewWeapon;
	AttachWeaponToSocket(CurrentWeapon,true);
	CurrentWeaponIndex = WeaponIndex;
}

