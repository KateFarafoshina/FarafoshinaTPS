// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/FarafoshinaTPSBaseController.h"
#include "EnhancedInputSubsystems.h"


void AFarafoshinaTPSBaseController::BeginPlay()
{
	Super::BeginPlay() ;
}

void AFarafoshinaTPSBaseController::SetupInputComponent()
{

	Super::SetupInputComponent();

	if (!IsLocalPlayerController()) 
		return;
	

	UEnhancedInputLocalPlayerSubsystem* Subsystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());


	if ( Subsystem )
	{
		for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
		{
				Subsystem->AddMappingContext(CurrentContext, 0);
		}
	}
	
}
