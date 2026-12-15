
#include "ChefPlayerController.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"


AChefPlayerController::AChefPlayerController()
{
}


void AChefPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// Get Local Player
	if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		// Get Enhanced Input Subsystem
		if (UEnhancedInputLocalPlayerSubsystem* InputSubsystem =
			LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			// Load and add Input Mapping Context
			if (UInputMappingContext* MappingContext = InputMapping.LoadSynchronous())
			{
				InputSubsystem->AddMappingContext(MappingContext, MappingPriority);
			}
		}
	}
}


void AChefPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// Get Enhanced Input Component
	UEnhancedInputComponent* EnhancedInput =
		Cast<UEnhancedInputComponent>(InputComponent);

	if (!EnhancedInput)
	{
		return;
	}

	// Bind Movement Action
	if (MoveAction)
	{
		EnhancedInput->BindAction(
			MoveAction,
			ETriggerEvent::Triggered,
			this,
			&AChefPlayerController::Movement
		);
	}
}


void AChefPlayerController::Movement(const FInputActionValue& Value)
{
	// Get Input Value
	const FVector2D MovementInput = Value.Get<FVector2D>();

	// TODO: Send input to the movement logic
}
