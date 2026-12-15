// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/FarafoshinaTPSPlayerCharacter.h"
#include "EnhancedInputComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/TPSWeaponComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

DEFINE_LOG_CATEGORY(logCrouch)

AFarafoshinaTPSPlayerCharacter::AFarafoshinaTPSPlayerCharacter()
{

	// Create a camera boom (pulls in towards the player if there is a collision)
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->TargetArmLength = 400.0f;
	SpringArm->bUsePawnControlRotation = true;

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;


}


void AFarafoshinaTPSPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);


	if (EnhancedInputComponent) {

		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AFarafoshinaTPSPlayerCharacter::Move);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AFarafoshinaTPSPlayerCharacter::Look);

		// Fire
		EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Started, this, &AFarafoshinaTPSPlayerCharacter::OnStartFire);
		EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Completed, this, &AFarafoshinaTPSPlayerCharacter::OnStopFire);


		// Zoom
		EnhancedInputComponent->BindAction(ZoomAction, ETriggerEvent::Started, this, &AFarafoshinaTPSPlayerCharacter::Zoom, true);
		EnhancedInputComponent->BindAction(ZoomAction, ETriggerEvent::Completed, this, &AFarafoshinaTPSPlayerCharacter::Zoom, false);

		// Reload
		EnhancedInputComponent->BindAction(ReloadAction, ETriggerEvent::Started, this, &AFarafoshinaTPSPlayerCharacter::Reload);


		EnhancedInputComponent->BindAction(
			CrouchAction, ETriggerEvent::Started,
			this, &AFarafoshinaTPSPlayerCharacter::ToggleCrouch);

		EnhancedInputComponent->BindAction(
			ProneAction,
			ETriggerEvent::Started,
			this,
			&AFarafoshinaTPSPlayerCharacter::ToggleProne);


	}
	else
	{
		UE_LOG(LogFarafoshinaTPSBaseCharacter, Error,
			TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system."
				"If you intend to use the legacy system, then you will need to update this C++ file."),
			*GetNameSafe(this));
	}
}

void AFarafoshinaTPSPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void AFarafoshinaTPSPlayerCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();


	if (GetController() != nullptr)
	{
		const FRotator Rotation = GetController()->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void AFarafoshinaTPSPlayerCharacter::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (GetController() != nullptr)
	{
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}


void AFarafoshinaTPSPlayerCharacter::ToggleCrouch(const FInputActionValue& Value)
{
	if (bIsProne)
	{
		return;
		//SetProne(false);   // лежим → встали в присед (не в стойку!)

	}
	else if (GetCharacterMovement()->IsCrouching())
	{
		// приседаем → встали в стойку
		GetCharacterMovement()->bWantsToCrouch = false;
	}
	else
	{
		// стоим → присели
		GetCharacterMovement()->bWantsToCrouch = true;
	}
}

void AFarafoshinaTPSPlayerCharacter::Zoom(bool bIsZooming)
{
	if (bIsZooming)
	{
		bUseControllerRotationYaw = true;
		FollowCamera->FieldOfView = 60.0f;
	}
	else
	{

		bUseControllerRotationYaw = false;
		FollowCamera->FieldOfView = 90.0f;

	}

}

bool AFarafoshinaTPSPlayerCharacter::CanFitCapsuleAt(const FVector& Location, float Radius, float HalfHeight) const
{
	if (!GetWorld() || !GetCapsuleComponent())
	{
		return false;
	}

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);

	const FCollisionShape Shape =
		FCollisionShape::MakeCapsule(Radius, HalfHeight);

	return !GetWorld()->OverlapBlockingTestByChannel(
		Location,
		GetActorQuat(),
		ECC_Pawn,
		Shape,
		QueryParams);

}



bool AFarafoshinaTPSPlayerCharacter::SetProne(bool bNewProne)
{
	UCapsuleComponent* Capsule = GetCapsuleComponent();

	UCharacterMovementComponent* Movement = GetCharacterMovement();

	if (!Capsule || !Movement || bNewProne == bIsProne)
	{
		return false;
	}

	// В этой простой версии ложимся только из стоячего положения.
	if (bNewProne && !IsCrouched())
	{
		return false;
	}

	const float OldRadius = Capsule->GetScaledCapsuleRadius();

	const float Radius = Capsule->GetUnscaledCapsuleRadius();
	const float OldHalfHeight = Capsule->GetUnscaledCapsuleHalfHeight();


	// При выходе из положения лёжа возвращаем высоту именно приседа,
	// а не высоту стоящего персонажа.
	const float TargetHalfHeight = bNewProne
		? FMath::Max(ProneCapsuleHalfHeight, Radius)
		: FMath::Max(Movement->CrouchedHalfHeight, Radius);

	const FVector TargetActorLocation =
		GetActorLocation() +
		FVector(0.0f, 0.0f, TargetHalfHeight - OldHalfHeight);

	if (!CanFitCapsuleAt(TargetActorLocation, Radius, TargetHalfHeight))
	{
		return false;
	}

	if (TargetHalfHeight < OldHalfHeight)
	{
		// Уменьшаем капсулу, затем опускаем персонажа.
		Capsule->SetCapsuleSize(Radius, TargetHalfHeight, true);
		SetActorLocation(
			TargetActorLocation, false, nullptr, ETeleportType::TeleportPhysics);
	}
	else
	{
		// Сначала поднимаем персонажа, затем увеличиваем капсулу.
		SetActorLocation(
			TargetActorLocation, false, nullptr, ETeleportType::TeleportPhysics);
		Capsule->SetCapsuleSize(Radius, TargetHalfHeight, true);
	}

	bIsProne = bNewProne;
	
	
	// Скорость лёжа — 50, в остальных случаях — обычная скорость ходьбы.
	// Вместо MaxWalkSpeed настраиваем оба параметра:
	Movement->MaxWalkSpeed = bNewProne ? ProneMaxWalkSpeed : NormalMaxWalkSpeed;
	Movement->MaxWalkSpeedCrouched = bNewProne ? ProneMaxWalkSpeed : CrouchedMaxWalkSpeed;

	return true;

}

void AFarafoshinaTPSPlayerCharacter::ToggleProne()
{
	if (!bIsProne && !IsCrouched())
	{
		UE_LOG(logCrouch, Warning, TEXT("First you have to crouch"));
		return;
	}
	SetProne(!bIsProne);
}


//
void AFarafoshinaTPSPlayerCharacter::OnDeath()
{
	Super::OnDeath();

	APlayerController* lPlayerController = Cast<APlayerController>(GetController());

	if(lPlayerController) {
		DisableInput(lPlayerController);
	}


}

void AFarafoshinaTPSPlayerCharacter::OnStartFire()
{
	bUseControllerRotationYaw = true;
	WeaponComponent->StartFire();
}

void AFarafoshinaTPSPlayerCharacter::OnStopFire()
{
	bUseControllerRotationYaw = false;
	WeaponComponent->StopFire();
}

void AFarafoshinaTPSPlayerCharacter::Reload()
{

	WeaponComponent->Reload();
}
