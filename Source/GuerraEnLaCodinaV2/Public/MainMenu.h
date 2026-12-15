#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MainMenu.generated.h"

class UButton;
class UImage;
class UWidget;
class UCanvasPanelSlot;
class UMaterialInstanceDynamic;

UCLASS(Abstract)
class GUERRAENLACODINAV2_API UMainMenu : public UUserWidget
{
    GENERATED_BODY()

public:
    // Next level to load when clicking Start
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Menu")
    FName GymLevelName = TEXT("Gym");

    //Line Speed
    UPROPERTY(EditAnywhere, Category = "Menu|Animation")
    float LineSpeed = 10.f;

    //Knife fade speed
    UPROPERTY(EditAnywhere, Category = "Menu|Animation")
    float KnifeFadeSpeed = 8.f;

    //Left knife position
    UPROPERTY(EditAnywhere, Category = "Menu|Animation")
    FVector2D KnifeOffset = FVector2D(-40.f, 0.f);

    //Right knife position
    UPROPERTY(EditAnywhere, Category = "Menu|Animation")
    FVector2D KnifeOffsetRight = FVector2D(40.f, 0.f);

protected:
    UPROPERTY(meta = (BindWidget)) TObjectPtr<UButton> Button_Start;
    UPROPERTY(meta = (BindWidget)) TObjectPtr<UButton> Button_NewGame;
    UPROPERTY(meta = (BindWidget)) TObjectPtr<UButton> Button_Settings;
    UPROPERTY(meta = (BindWidget)) TObjectPtr<UButton> Button_Quit;

    UPROPERTY(meta = (BindWidget)) TObjectPtr<UImage> Image_Line1;
    UPROPERTY(meta = (BindWidget)) TObjectPtr<UImage> Image_Line2;
    UPROPERTY(meta = (BindWidget)) TObjectPtr<UImage> Image_Line3;
    UPROPERTY(meta = (BindWidget)) TObjectPtr<UImage> Image_Line4;

    //Left knife inside retainer box
    UPROPERTY(meta = (BindWidget)) TObjectPtr<UImage> Image_Knife;

    //Right knife inside retainer box
    UPROPERTY(meta = (BindWidget)) TObjectPtr<UImage> Image_Knife_1;

    virtual void NativeConstruct() override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
    UFUNCTION() void OnStartClicked();
    UFUNCTION() void OnNewGameClicked();
    UFUNCTION() void OnSettingsClicked();
    UFUNCTION() void OnQuitClicked();

    //Searches the retainer box of the knife
    void SetupKnife(UImage* Knife, TObjectPtr<UWidget>& OutContainer, TObjectPtr<UCanvasPanelSlot>& OutSlot);

    //Place Knife in place near button
    void PlaceKnife(UImage* Knife, UWidget* Container, UCanvasPanelSlot* KnifeCanvasSlot, UButton* Target, bool bRight);

    //Position 0 = Start, 1 = NewGame, 2 = Settings, 3 = Quit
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