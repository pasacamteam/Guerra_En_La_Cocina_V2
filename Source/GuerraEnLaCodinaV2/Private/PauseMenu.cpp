#include "PauseMenu.h"
#include "HUDManager.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/PanelWidget.h"
#include "Components/CanvasPanelSlot.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

void UPauseMenu::SetupKnife(UImage* Knife, TObjectPtr<UWidget>& OutContainer, TObjectPtr<UCanvasPanelSlot>& OutSlot)
{
    OutContainer = nullptr;
    OutSlot = nullptr;

    if (!Knife)
    {
        return;
    }

    //Widget that contains the knife
    UWidget* Current = Knife;
    UCanvasPanelSlot* FoundSlot = Cast<UCanvasPanelSlot>(Current->Slot);
    while (!FoundSlot && Current->GetParent())
    {
        Current = Current->GetParent();
        FoundSlot = Cast<UCanvasPanelSlot>(Current->Slot);
    }

    if (FoundSlot)
    {
        OutContainer = Current;
        OutSlot = FoundSlot;

        FoundSlot->SetAnchors(FAnchors(0.f, 0.f, 0.f, 0.f));
        FoundSlot->SetAlignment(FVector2D(0.f, 0.f));
        FoundSlot->SetAutoSize(true);
        Current->SetRenderOpacity(1.f);
        Current->SetVisibility(ESlateVisibility::HitTestInvisible);
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("PauseMenu: %s no esta dentro de un Canvas Panel."), *Knife->GetName());
    }

    Knife->SetRenderOpacity(0.f);
    Knife->SetVisibility(ESlateVisibility::HitTestInvisible);
}

void UPauseMenu::PlaceKnife(UImage* Knife, UWidget* Container, UCanvasPanelSlot* KnifeCanvasSlot, UButton* Target, bool bRight)
{
    if (!Knife || !Container || !KnifeCanvasSlot || !Target)
    {
        return;
    }

    UPanelWidget* Canvas = Container->GetParent();
    if (!Canvas)
    {
        return;
    }

    const FGeometry& ButtonGeo = Target->GetCachedGeometry();
    const FVector2D ButtonPos = Canvas->GetCachedGeometry().AbsoluteToLocal(ButtonGeo.GetAbsolutePosition());
    const FVector2D ButtonSize = ButtonGeo.GetLocalSize();

    FVector2D ContainerSize = Container->GetCachedGeometry().GetLocalSize();
    if (ContainerSize.IsNearlyZero())
    {
        ContainerSize = Knife->GetBrush().GetImageSize();
    }

    const float Y = ButtonPos.Y + (ButtonSize.Y - ContainerSize.Y) * 0.5f;

    FVector2D Pos;
    if (bRight)
    {
        Pos = FVector2D(ButtonPos.X + ButtonSize.X + KnifeOffsetRight.X, Y + KnifeOffsetRight.Y);
    }
    else
    {
        Pos = FVector2D(ButtonPos.X - ContainerSize.X + KnifeOffset.X, Y + KnifeOffset.Y);
    }

    KnifeCanvasSlot->SetPosition(Pos);
}

void UPauseMenu::NativeConstruct()
{
    Super::NativeConstruct();

    Buttons = { Button_MainMenu, Button_Settings, Button_Quit };
    Lines = { Image_Line2,     Image_Line2_1,   Image_Line2_2 };

    LineMIDs.Reset();
    LineProgress.Reset();

    for (UImage* Line : Lines)
    {
        UMaterialInstanceDynamic* MID = Line ? Line->GetDynamicMaterial() : nullptr;
        if (MID)
        {
            MID->SetScalarParameterValue(TEXT("Progress"), 0.f);
        }
        LineMIDs.Add(MID);
        LineProgress.Add(0.f);
    }

    SetupKnife(Image_Knife, KnifeContainer, KnifeSlot);
    SetupKnife(Image_Knife_1, Knife2Container, Knife2Slot);

    Button_MainMenu->OnClicked.AddDynamic(this, &UPauseMenu::OnMainMenuClicked);
    Button_Settings->OnClicked.AddDynamic(this, &UPauseMenu::OnSettingsClicked);
    Button_Quit->OnClicked.AddDynamic(this, &UPauseMenu::OnQuitClicked);
}

void UPauseMenu::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);

    int32 HoveredIndex = INDEX_NONE;

    for (int32 i = 0; i < Buttons.Num(); ++i)
    {
        if (!Buttons[i])
        {
            continue;
        }

        if (Buttons[i]->IsHovered())
        {
            HoveredIndex = i;
        }

        //Line just when button is pressed
        const bool bPressed = Buttons[i]->IsPressed();
        LineProgress[i] = FMath::FInterpConstantTo(LineProgress[i], bPressed ? 1.f : 0.f, InDeltaTime, LineSpeed);

        if (LineMIDs[i])
        {
            LineMIDs[i]->SetScalarParameterValue(TEXT("Progress"), LineProgress[i]);
        }
    }

    if (HoveredIndex != INDEX_NONE)
    {
        LastHovered = HoveredIndex;
    }

    KnifeOpacity = FMath::FInterpConstantTo(KnifeOpacity, HoveredIndex != INDEX_NONE ? 1.f : 0.f, InDeltaTime, KnifeFadeSpeed);

    if (Image_Knife)
    {
        Image_Knife->SetRenderOpacity(KnifeOpacity);
    }
    if (Image_Knife_1)
    {
        Image_Knife_1->SetRenderOpacity(KnifeOpacity);
    }

    UButton* Target = Buttons[LastHovered];
    PlaceKnife(Image_Knife, KnifeContainer, KnifeSlot, Target, false);
    PlaceKnife(Image_Knife_1, Knife2Container, Knife2Slot, Target, true);
}

void UPauseMenu::OnMainMenuClicked()
{
    //HUD close pause menu and go to main menu
    if (APlayerController* PC = GetOwningPlayer())
    {
        if (AHUDManager* HUDManager = Cast<AHUDManager>(PC->GetHUD()))
        {
            HUDManager->GoToMainMenu();
            return;
        }
    }

    //If no HUDManager, just open the main menu level
    UGameplayStatics::SetGamePaused(this, false);
    UGameplayStatics::OpenLevel(this, TEXT("MainMenu"));
}

void UPauseMenu::OnSettingsClicked()
{
    
}

void UPauseMenu::OnQuitClicked()
{
    UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}