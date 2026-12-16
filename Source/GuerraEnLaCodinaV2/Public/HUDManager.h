#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "InputCoreTypes.h"
#include "GameManager/GMState.h"  
#include "HUDManager.generated.h"

class UUserWidget;

UCLASS()
class GUERRAENLACODINAV2_API AHUDManager : public AHUD
{
    GENERATED_BODY()

public:

    //Widget Main Menu
    UPROPERTY(EditDefaultsOnly, Category = "HUD")
    TSubclassOf<UUserWidget> MainMenuWidgetClass;

    //Main Menu Level Name
    UPROPERTY(EditDefaultsOnly, Category = "HUD")
    FName MainMenuLevelName = TEXT("MainMenu");

    //Widget Pause Menu
    UPROPERTY(EditDefaultsOnly, Category = "HUD|Pause")
    TSubclassOf<UUserWidget> PauseMenuWidgetClass;

    //Level were pause menu is used
    UPROPERTY(EditDefaultsOnly, Category = "HUD|Pause")
    FName PauseLevelName = TEXT("Gym");

    //Key to open pause menu
    UPROPERTY(EditDefaultsOnly, Category = "HUD|Pause")
    FKey PauseKey = EKeys::N;

    //Pause Menu Fuctions
    void TogglePause();
    void OpenPause();
    void ClosePause();
    bool IsPauseOpen() const;

    //Return to Main Menu
    void GoToMainMenu();

    //Receive the current state from the GameManager
    void SetGameState(EGMState NewState);

    EGMState GetGameState() const { return CurrentGMState; }

    //Depending on the current state, pause menu may or may not be allowed
    bool IsPauseAllowed() const;

protected:

    virtual void BeginPlay() override;

    virtual void EndPlay(
        const EEndPlayReason::Type EndPlayReason
    ) override;

private:

    UPROPERTY()
    TObjectPtr<UUserWidget> MainMenuWidget;

    UPROPERTY()
    TObjectPtr<UUserWidget> PauseWidget;

    //Actual state
    EGMState CurrentGMState = EGMState::StarGame;

    
    bool bStateReceived = false;

    
    void ApplyGameState();

 
    void OnEnterStarGame();          //MainMenu(done)
    void OnEnterPreparation();       //Pause nearly done 
    void OnEnterFight();             //Pending
    void OnEnterLoot();              //Pending
    void OnEnterLevelTransition();   //Pending
    void OnEnterEndGame();           //Pending
};