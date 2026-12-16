#include "GameManager/GameManager.h"
#include "Kismet/GameplayStatics.h"

AGameManager::AGameManager()
{
	ActualState = EGMState::StarGame;
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, TEXT("Constructor"));
	}
}

void AGameManager::BeginPlay()
{
	Super::BeginPlay();
	ActiveActualState();
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, TEXT("BeginPlay"));
	}
}

void AGameManager::ActiveActualState()
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, TEXT("ActualState"));
	}
	switch (ActualState)
	{
	case EGMState::StarGame:
		ActivarStarGame();
		break;
	case EGMState::Preparation:
		ActivarPreparation();
		break;
	case EGMState::Fight:
		ActivarFight();
		break;
	case EGMState::Loot:
		ActivarLoot();
		break;
	case EGMState::LevelTransition:
		ActivarLevelTransition();
		break;
	case EGMState::EndGame:
		ActivarEndGame();
		break;
	}
}

void AGameManager::EndActualState()
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, TEXT("End"));
	}
	switch (ActualState)
	{
	case EGMState::StarGame:
		ActualState = EGMState::Preparation;
		break;

	case EGMState::Preparation:
		ActualState = EGMState::Fight;
		break;

	case EGMState::Fight:
		ActualState = EGMState::Loot;
		break;

	case EGMState::Loot:
		ActualState = EGMState::LevelTransition;
		break;

	case EGMState::LevelTransition:
		ActualState = EGMState::Preparation;
		break;

	case EGMState::EndGame:
		ActualState = EGMState::StarGame;
		break;
	}

	ActiveActualState();
}

void AGameManager::ActivarStarGame(){
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Purple, TEXT("StarGame"));
	}
	EndActualState();
}
void AGameManager::ActivarPreparation() {
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Purple, TEXT("Preparation"));
	}
}
void AGameManager::ActivarFight() {
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Purple, TEXT("Fight"));
	}
}
void AGameManager::ActivarLoot() {
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Purple, TEXT("Loot"));
	}
}
void AGameManager::ActivarLevelTransition() {
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Purple, TEXT("LevelTransition"));
	}
}
void AGameManager::ActivarEndGame() {
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Purple, TEXT("EndGame"));
	}
}

void AGameManager::RestartLevel(){
	FString NombreNivelActual = UGameplayStatics::GetCurrentLevelName(this);
	UGameplayStatics::OpenLevel(this, FName(*NombreNivelActual));
}
