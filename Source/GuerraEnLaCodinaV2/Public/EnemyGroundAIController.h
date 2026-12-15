// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "EnemyGroundAIController.generated.h"

/**
 * 
 */
UCLASS()
class GUERRAENLACODINAV2_API AEnemyGroundAIController : public AAIController
{
	GENERATED_BODY()

protected:

	virtual void OnPossess(APawn* InPawn) override;
	
};
