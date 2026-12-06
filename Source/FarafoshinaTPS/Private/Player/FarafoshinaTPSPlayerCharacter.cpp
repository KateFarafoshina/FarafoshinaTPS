// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/FarafoshinaTPSPlayerCharacter.h"
#include "EnhancedInputComponent.h"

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

		///////////////////////
		EnhancedInputComponent->BindAction(
			CrouchAction, ETriggerEvent::Started,
			this, &AFarafoshinaTPSPlayerCharacter::StartCrouch);

		EnhancedInputComponent->BindAction(
			CrouchAction, ETriggerEvent::Completed,
			this, &AFarafoshinaTPSPlayerCharacter::StopCrouch);

		EnhancedInputComponent->BindAction(
			CrouchAction, ETriggerEvent::Canceled,
			this, &AFarafoshinaTPSPlayerCharacter::StopCrouch);
		///////////////////////////////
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




//////////////////////////////
void AFarafoshinaTPSPlayerCharacter::StartCrouch()
{
	UE_LOG(logCrouch, Warning, TEXT("Crouching"));
	Crouch();
}

void AFarafoshinaTPSPlayerCharacter::StopCrouch()
{
	UE_LOG(logCrouch, Warning, TEXT("STOP Crouching"));
	UnCrouch();
}



/////////////////////////////

//
void AFarafoshinaTPSPlayerCharacter::OnDeath()
{
	Super::OnDeath();

	APlayerController* lPlayerController = Cast<APlayerController>(GetController());

	if(lPlayerController) {
		DisableInput(lPlayerController);
	}

}
