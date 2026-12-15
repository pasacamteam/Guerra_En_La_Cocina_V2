// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyGroundAIController.h"

#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"

void AEnemyGroundAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	// Buscamos al personaje del jugador
	ACharacter* PlayerCharacter = UGameplayStatics::GetPlayerCharacter(this, 0);

	// Comprobamos que el jugador exista
	if (PlayerCharacter != nullptr)
	{
		// Ordenamos al enemigo perseguir al jugador
		MoveToActor(PlayerCharacter, 100.0f);
	}
}