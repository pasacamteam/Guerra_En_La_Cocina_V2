#include "HUDManager.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/PlayerController.h"

void AHUDManager::BeginPlay()
{
    Super::BeginPlay();

    APlayerController* PC = GetOwningPlayerController();
    if (!PC || !MainMenuWidgetClass)
    {
        return;
    }

    MainMenuWidget = CreateWidget<UUserWidget>(PC, MainMenuWidgetClass);
    if (MainMenuWidget)
    {
        MainMenuWidget->AddToViewport();

        //Mouse cursor on menu
        FInputModeUIOnly InputMode;
        InputMode.SetWidgetToFocus(MainMenuWidget->TakeWidget());
        PC->SetInputMode(InputMode);
        PC->SetShowMouseCursor(true);
    }
}