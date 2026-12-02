#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "HUDManager.generated.h"

class UUserWidget;

UCLASS()
class GUERRAENLACODINAV2_API AHUDManager : public AHUD
{
    GENERATED_BODY()

public:
    //Widget class to use for the main menu
    UPROPERTY(EditDefaultsOnly, Category = "HUD")
    TSubclassOf<UUserWidget> MainMenuWidgetClass;

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY()
    TObjectPtr<UUserWidget> MainMenuWidget;
};