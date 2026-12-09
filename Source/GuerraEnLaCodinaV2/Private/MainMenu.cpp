#include "MainMenu.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/PanelWidget.h"
#include "Components/CanvasPanelSlot.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

void UMainMenu::SetupKnife(UImage* Knife, TObjectPtr<UWidget>& OutContainer, TObjectPtr<UCanvasPanelSlot>& OutSlot)
{
    OutContainer = nullptr;
    OutSlot = nullptr;

    if (!Knife)
    {
        return;
    }

    // Knife inside a retainer box that is inside a Canvas Panel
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

        //Retainer box move freely inside the Canvas Panel
        FoundSlot->SetAnchors(FAnchors(0.f, 0.f, 0.f, 0.f));
        FoundSlot->SetAlignment(FVector2D(0.f, 0.f));
        FoundSlot->SetAutoSize(true);
        Current->SetRenderOpacity(1.f);
        Current->SetVisibility(ESlateVisibility::HitTestInvisible);
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("MainMenu: %s no esta dentro de un Canvas Panel."), *Knife->GetName());
    }

    //Fade image
    Knife->SetRenderOpacity(0.f);
    Knife->SetVisibility(ESlateVisibility::HitTestInvisible);
}

void UMainMenu::PlaceKnife(UImage* Knife, UWidget* Container, UCanvasPanelSlot* KnifeCanvasSlot, UButton* Target, bool bRight)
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

    //Button position and size
    const FGeometry& ButtonGeo = Target->GetCachedGeometry();
    const FVector2D ButtonPos = Canvas->GetCachedGeometry().AbsoluteToLocal(ButtonGeo.GetAbsolutePosition());
    const FVector2D ButtonSize = ButtonGeo.GetLocalSize();

    // Retainer box size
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

void UMainMenu::NativeConstruct()
{
    Super::NativeConstruct();

    Buttons = { Button_Start, Button_NewGame, Button_Settings, Button_Quit };
    Lines = { Image_Line1,  Image_Line2,    Image_Line3,     Image_Line4 };

    LineMIDs.Reset();
    LineProgress.Reset();

    for (UImage* Line : Lines)
    {
        //Modify the material of the line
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

    Button_Start->OnClicked.AddDynamic(this, &UMainMenu::OnStartClicked);
    Button_NewGame->OnClicked.AddDynamic(this, &UMainMenu::OnNewGameClicked);
    Button_Settings->OnClicked.AddDynamic(this, &UMainMenu::OnSettingsClicked);
    Button_Quit->OnClicked.AddDynamic(this, &UMainMenu::OnQuitClicked);
}

void UMainMenu::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);

    int32 HoveredIndex = INDEX_NONE;

    for (int32 i = 0; i < Buttons.Num(); ++i)
    {
        if (!Buttons[i])
        {
            continue;
        }

        //Hovered button index
        if (Buttons[i]->IsHovered())
        {
            HoveredIndex = i;
        }

        //Line draw only when button pressed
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

    //Hover knife fade in/out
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

void UMainMenu::OnStartClicked()
{
    
    UGameplayStatics::OpenLevel(this, GymLevelName);
}

void UMainMenu::OnNewGameClicked()
{
    //Future implementation
}

void UMainMenu::OnSettingsClicked()
{
    //Future implementation
}

void UMainMenu::OnQuitClicked()
{
    UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}