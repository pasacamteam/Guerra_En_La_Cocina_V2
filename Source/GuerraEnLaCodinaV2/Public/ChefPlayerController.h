
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"

#include "InputAction.h"
#include "InputActionValue.h"
#include "InputMappingContext.h"

#include "ChefPlayerController.generated.h"

UCLASS()
class GUERRAENLACODINAV2_API AChefPlayerController : public APlayerController
{
	GENERATED_BODY()

public:

	AChefPlayerController();

	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

private:

	// Input functions
	void Movement(const FInputActionValue& Value);

	// Input Mapping
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TSoftObjectPtr<UInputMappingContext> InputMapping;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	int32 MappingPriority = 0;

	// Input Actions
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction = nullptr;
};
