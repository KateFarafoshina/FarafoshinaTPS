// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/FarafoshinaTPSBaseCharacter.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/TPSHealthComponent.h"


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

	HealthComponent = CreateDefaultSubobject<UTPSHealthComponent>("HealthComponent");

}



//
void AFarafoshinaTPSBaseCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	HealthComponent->OnDeath.AddDynamic(this, &AFarafoshinaTPSBaseCharacter::OnDeath);
	HealthComponent->OnHealthChanged.AddDynamic(this, &AFarafoshinaTPSBaseCharacter::HealthChanged);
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


