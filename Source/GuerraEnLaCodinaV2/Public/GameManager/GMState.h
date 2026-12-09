#pragma once

#include "CoreMinimal.h"
#include "GMState.generated.h"

UENUM(BlueprintType)
enum class EGMState : uint8
{
    Loot,
    Fight,
    Preparation,
    StarGame,
    EndGame,
    LevelTransition
};
