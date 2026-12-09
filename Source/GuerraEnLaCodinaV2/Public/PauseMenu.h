#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PauseMenu.generated.h"

class UButton;
class UImage;
class UWidget;
class UCanvasPanelSlot;
class UMaterialInstanceDynamic;

UCLASS(Abstract)
class GUERRAENLACODINAV2_API UPauseMenu : public UUserWidget
{
    GENERATED_BODY()

public:
    //Line speed
    UPROPERTY(EditAnywhere, Category = "Pause|Animation")
    float LineSpeed = 10.f;

    //Knife fade speed
    UPROPERTY(EditAnywhere, Category = "Pause|Animation")
    float KnifeFadeSpeed = 8.f;

    //Left knife
    UPROPERTY(EditAnywhere, Category = "Pause|Animation")
    FVector2D KnifeOffset = FVector2D(-40.f, 0.f);

    //Right knife
    UPROPERTY(EditAnywhere, Category = "Pause|Animation")
    FVector2D KnifeOffsetRight = FVector2D(40.f, 0.f);

protected:
    UPROPERTY(meta = (BindWidget)) TObjectPtr<UButton> Button_MainMenu;
    UPROPERTY(meta = (BindWidget)) TObjectPtr<UButton> Button_Settings;
    UPROPERTY(meta = (BindWidget)) TObjectPtr<UButton> Button_Quit;

    //MainMenu, Settings, Quit
    UPROPERTY(meta = (BindWidget)) TObjectPtr<UImage> Image_Line2;
    UPROPERTY(meta = (BindWidget)) TObjectPtr<UImage> Image_Line2_1;
    UPROPERTY(meta = (BindWidget)) TObjectPtr<UImage> Image_Line2_2;

    //Left knife inside a retainer box
    UPROPERTY(meta = (BindWidget)) TObjectPtr<UImage> Image_Knife;
    //Right knife inside a retainer box
    UPROPERTY(meta = (BindWidget)) TObjectPtr<UImage> Image_Knife_1;

    virtual void NativeConstruct() override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
    UFUNCTION() void OnMainMenuClicked();
    UFUNCTION() void OnSettingsClicked();
    UFUNCTION() void OnQuitClicked();

    void SetupKnife(UImage* Knife, TObjectPtr<UWidget>& OutContainer, TObjectPtr<UCanvasPanelSlot>& OutSlot);
    void PlaceKnife(UImage* Knife, UWidget* Container, UCanvasPanelSlot* KnifeCanvasSlot, UButton* Target, bool bRight);

    // Position 0 = MainMenu, 1 = Settings, 2 = Quit
    UPROPERTY() TArray<TObjectPtr<UButton>> Buttons;
    UPROPERTY() TArray<TObjectPtr<UImage>> Lines;
    UPROPERTY() TArray<TObjectPtr<UMaterialInstanceDynamic>> LineMIDs;
    TArray<float> LineProgress;

    UPROPERTY() TObjectPtr<UWidget> KnifeContainer;
    UPROPERTY() TObjectPtr<UCanvasPanelSlot> KnifeSlot;
    UPROPERTY() TObjectPtr<UWidget> Knife2Container;
    UPROPERTY() TObjectPtr<UCanvasPanelSlot> Knife2Slot;

    int32 LastHovered = 0;
    float KnifeOpacity = 0.f;
};