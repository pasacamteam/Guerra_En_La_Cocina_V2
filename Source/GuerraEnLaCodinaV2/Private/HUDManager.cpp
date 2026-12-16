
#include "HUDManager.h"

#include "Blueprint/UserWidget.h"
#include "GameFramework/PlayerController.h"
#include "Components/InputComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "TimerManager.h"

void AHUDManager::BeginPlay()
{
    Super::BeginPlay();

    APlayerController* PC = GetOwningPlayerController();

    if (!PC)
    {
        return;
    }

    //Current level name
    const FString LevelName =
        UGameplayStatics::GetCurrentLevelName(this, true);

    //Pause menu in GMY Level
    if (LevelName.Equals(
        PauseLevelName.ToString(),
        ESearchCase::IgnoreCase))
    {
        //Hide mouse cursor and set input mode to game only
        PC->SetInputMode(FInputModeGameOnly());

        PC->SetShowMouseCursor(false);

        //Game is not paused
        UGameplayStatics::SetGamePaused(this, false);

        if (PauseMenuWidgetClass)
        {
            EnableInput(PC);

            if (InputComponent)
            {
                //Pause key
                FInputKeyBinding& Binding =
                    InputComponent->BindKey(
                        PauseKey,
                        IE_Pressed,
                        this,
                        &AHUDManager::TogglePause
                    );

                //Pause key works even when the game is paused
                Binding.bExecuteWhenPaused = true;
            }
        }

        return;
    }

    //Main menu Level
    if (LevelName.Equals(
        MainMenuLevelName.ToString(),
        ESearchCase::IgnoreCase))
    {
        if (!MainMenuWidgetClass)
        {
            return;
        }

        MainMenuWidget = CreateWidget<UUserWidget>(
            PC,
            MainMenuWidgetClass
        );

        if (MainMenuWidget)
        {
            MainMenuWidget->AddToViewport();

            FInputModeUIOnly InputMode;

            InputMode.SetWidgetToFocus(
                MainMenuWidget->TakeWidget()
            );

            PC->SetInputMode(InputMode);

            PC->SetShowMouseCursor(true);
        }
    }
}

void AHUDManager::EndPlay(
    const EEndPlayReason::Type EndPlayReason)
{
    //Clean pause menu
    if (PauseWidget)
    {
        PauseWidget->RemoveFromParent();
        PauseWidget = nullptr;
    }

    //Clean main menu
    if (MainMenuWidget)
    {
        MainMenuWidget->RemoveFromParent();
        MainMenuWidget = nullptr;
    }

    Super::EndPlay(EndPlayReason);
}

//GameManager state

void AHUDManager::SetGameState(EGMState NewState)
{
    
    if (bStateReceived && CurrentGMState == NewState)
    {
        return;
    }

    CurrentGMState = NewState;
    bStateReceived = true;

    ApplyGameState();
}

bool AHUDManager::IsPauseAllowed() const
{
    
    if (!bStateReceived)
    {
        return true;
    }

   
    return CurrentGMState != EGMState::StarGame;
}

void AHUDManager::ApplyGameState()
{
    switch (CurrentGMState)
    {
    case EGMState::StarGame:
        OnEnterStarGame();
        break;
    case EGMState::Preparation:
        OnEnterPreparation();
        break;
    case EGMState::Fight:
        OnEnterFight();
        break;
    case EGMState::Loot:
        OnEnterLoot();
        break;
    case EGMState::LevelTransition:
        OnEnterLevelTransition();
        break;
    case EGMState::EndGame:
        OnEnterEndGame();
        break;
    }
}

void AHUDManager::OnEnterStarGame(){
    if (IsPauseOpen())
    {
        ClosePause();
    }

    if (MainMenuWidget)
    {
        MainMenuWidget->SetVisibility(ESlateVisibility::Visible);
    }
}

void AHUDManager::OnEnterPreparation()
{
    
}

void AHUDManager::OnEnterFight()
{
    
}

void AHUDManager::OnEnterLoot()
{
   
}

void AHUDManager::OnEnterLevelTransition()
{
   
}

void AHUDManager::OnEnterEndGame()
{
    
}

// Pause
bool AHUDManager::IsPauseOpen() const
{
    return PauseWidget && PauseWidget->IsInViewport();
}

void AHUDManager::TogglePause()
{
    if (IsPauseOpen())
    {
        ClosePause();
    }
    else
    {
        OpenPause();
    }
}

void AHUDManager::OpenPause()
{
    APlayerController* PC = GetOwningPlayerController();

    if (!PC || !PauseMenuWidgetClass || IsPauseOpen() || !IsPauseAllowed())
    {
        return;
    }

    //Pause
    PauseWidget = CreateWidget<UUserWidget>(
        PC,
        PauseMenuWidgetClass
    );

    if (!PauseWidget)
    {
        return;
    }

    PauseWidget->AddToViewport(10);

    //Pause Game
    UGameplayStatics::SetGamePaused(this, true);

    //Interact with the pause menu
    FInputModeGameAndUI InputMode;

    InputMode.SetWidgetToFocus(
        PauseWidget->TakeWidget()
    );

    InputMode.SetLockMouseToViewportBehavior(
        EMouseLockMode::DoNotLock
    );

    InputMode.SetHideCursorDuringCapture(false);

    PC->SetInputMode(InputMode);

    PC->SetShowMouseCursor(true);
}

void AHUDManager::ClosePause()
{
    APlayerController* PC = GetOwningPlayerController();

    //Close pause menu
    if (PauseWidget)
    {
        PauseWidget->RemoveFromParent();
        PauseWidget = nullptr;
    }

    //Reactivate game
    UGameplayStatics::SetGamePaused(this, false);

    if (PC)
    {
        PC->SetInputMode(FInputModeGameOnly());

        PC->SetShowMouseCursor(false);
    }
}

void AHUDManager::GoToMainMenu()
{
    //Close pause menu if its open
    ClosePause();

    UWorld* World = GetWorld();

    if (!World)
    {
        return;
    }

    //Upload the level change
    TWeakObjectPtr<AHUDManager> WeakThis(this);

    const FName Level = MainMenuLevelName;

    World->GetTimerManager().SetTimerForNextTick(
        [WeakThis, Level]()
        {
            if (WeakThis.IsValid())
            {
                UGameplayStatics::OpenLevel(
                    WeakThis.Get(),
                    Level
                );
            }
        }
    );
}