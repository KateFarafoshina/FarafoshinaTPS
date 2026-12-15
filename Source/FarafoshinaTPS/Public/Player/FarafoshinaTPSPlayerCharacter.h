// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Player/FarafoshinaTPSBaseCharacter.h"
#include "InputActionValue.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "FarafoshinaTPSPlayerCharacter.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(logCrouch, All, All)
/**
 * 
 */
UCLASS()
class FARAFOSHINATPS_API AFarafoshinaTPSPlayerCharacter : public AFarafoshinaTPSBaseCharacter
{
	GENERATED_BODY()
	
		/** METHODS **/

public:

	AFarafoshinaTPSPlayerCharacter();

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:

	virtual void BeginPlay() override;


	void Move(const FInputActionValue& Value);

	void Look(const FInputActionValue& Value);

	void ToggleCrouch(const FInputActionValue& Value);

	void Zoom(bool bIsZooming);

	void OnDeath() override;



	/* Weapons */

	void OnStartFire();

	void OnStopFire();

	void Reload();



	UFUNCTION(BlueprintPure, Category = "Movement|Prone")
	bool IsProne() const { return bIsProne; }

	UFUNCTION()
	void ToggleProne();

	bool SetProne(bool bNewProne);
	bool CanFitCapsuleAt(
		const FVector& Location,
		float Radius,
		float HalfHeight) const;





		/** PROPERTIES **/

private:

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UE|Components", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* SpringArm;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UE|Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;


protected:
	/** Jump Input Action */
	UPROPERTY(EditAnywhere, Category = "UE|Input")
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, Category = "UE|Input")
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, Category = "UE|Input")
	UInputAction* LookAction;

	/**Crouch Input Action*/
	UPROPERTY(EditAnywhere, Category = "UE|Input")
	UInputAction* CrouchAction;

	UPROPERTY(EditAnywhere, Category = "UE|Input")
	UInputAction* FireAction;

	UPROPERTY(EditAnywhere, Category = "UE|Input")
	UInputAction* ZoomAction;

	UPROPERTY(EditAnywhere, Category = "UE|Input")
	UInputAction* ReloadAction;

	/////////////////////////////

	UPROPERTY(EditDefaultsOnly, Category = "Movement|Prone")
	float ProneCapsuleRadius = 28.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Movement|Prone")
	float ProneCapsuleHalfHeight = 30.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Movement|Prone",
		meta = (AllowPrivateAccess = "true"))
	bool bIsProne = false;

	UPROPERTY(EditAnywhere, Category = "UE|Input")
	UInputAction* ProneAction;


	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement|Prone")
	float ProneMaxWalkSpeed = 50.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement|Prone")
	float NormalMaxWalkSpeed = 500.0f;

	// Скорость в приседе 
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement|Prone")
	float CrouchedMaxWalkSpeed = 300.0f;

	//////////////////////////////

};
