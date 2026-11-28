// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Controller.h"
#include "FarafoshinaTPSBaseController.generated.h"

class UInputMappingContext;


UCLASS()
class FARAFOSHINATPS_API AFarafoshinaTPSBaseController : public APlayerController
{
	GENERATED_BODY()
	
	// METHOD
	
protected:


	virtual void BeginPlay() override;

	virtual void SetupInputComponent() override;



	//PROPERTIES


protected:

	/** Mapping Contexts */
	UPROPERTY(EditAnywhere, Category = "UE|Input|Input Mappings")
	TArray<UInputMappingContext*> DefaultMappingContexts;
};
