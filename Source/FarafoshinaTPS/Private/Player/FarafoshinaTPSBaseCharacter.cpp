// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/FarafoshinaTPSBaseCharacter.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/TPSHealthComponent.h"
#include "Components/TPSWeaponComponent.h"


DEFINE_LOG_CATEGORY(LogFarafoshinaTPSBaseCharacter)


AFarafoshinaTPSBaseCharacter::AFarafoshinaTPSBaseCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	// Health Component
	HealthComponent = CreateDefaultSubobject<UTPSHealthComponent>("HealthComponent");

	// Weapon Component
	WeaponComponent = CreateDefaultSubobject<UTPSWeaponComponent>("WeaponComponent");
}




//
void AFarafoshinaTPSBaseCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	check(HealthComponent);
	check(WeaponComponent);
	
}

void AFarafoshinaTPSBaseCharacter::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	
	HealthComponent->InitHealthComponent();
	
	HealthComponent->OnDeath.AddDynamic(this, &AFarafoshinaTPSBaseCharacter::OnDeath);
	HealthComponent->OnHealthChanged.AddDynamic(this, &AFarafoshinaTPSBaseCharacter::HealthChanged);
	
	WeaponComponent->InitWeaponComponent();
}

bool AFarafoshinaTPSBaseCharacter::GetAimPoint(FHitResult& Hit, FVector& AimPoint, float TraceDistance) const
{
	APlayerController* lController = GetController<APlayerController>();
	
	if (!lController) 
	{
		return false;
	}

	FVector lViewLocation;
	FRotator lViewRotation;
	lController->GetPlayerViewPoint(lViewLocation, lViewRotation);

	FVector lAimDirection = lViewRotation.Vector();
	FVector lTraceEnd = lViewLocation + lAimDirection * TraceDistance;

	FHitResult lHit;
	FCollisionQueryParams lParams;
	lParams.AddIgnoredActor(this);


	if (GetWorld()->LineTraceSingleByChannel(lHit, lViewLocation, lTraceEnd, ECC_Visibility, lParams))
	{
		Hit = lHit;
		AimPoint = lHit.Location;
		return true;
	}

	AimPoint = lTraceEnd;
	return true;
}

float AFarafoshinaTPSBaseCharacter::PlayReloadAnimation()
{
	if (!ReloadAnimMontage)
	{
		return 0.f;
	}

	// Монтаж играется на меше поверх AnimBP — локомоция не ломается
	const float lReloadTime = GetMesh()->GetAnimInstance()->Montage_Play(ReloadAnimMontage);
	return lReloadTime;
}

//
void AFarafoshinaTPSBaseCharacter::OnDeath()
{
	GetCharacterMovement()->DisableMovement();
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	GetMesh()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	GetMesh()->SetSimulatePhysics(true);
}

//
void AFarafoshinaTPSBaseCharacter::HealthChanged(float Health, float HealthDelta)
{

	UE_LOG(LogFarafoshinaTPSBaseCharacter, Warning, TEXT("BaseCharacter`s health was changed from %f to %f"), Health, 
		HealthDelta);
}


