// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "FarafoshinaTPSBaseCharacter.generated.h"



DECLARE_LOG_CATEGORY_EXTERN(LogFarafoshinaTPSBaseCharacter, Log, All);

UCLASS()
class FARAFOSHINATPS_API AFarafoshinaTPSBaseCharacter : public ACharacter
{
	GENERATED_BODY()


	// METHODS


public:

	AFarafoshinaTPSBaseCharacter();

protected:

	virtual void BeginPlay() override;

public:	



	// PROPERTIES

public:




};
