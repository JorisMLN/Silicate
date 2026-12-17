#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "SilicateGameModeBase.generated.h"

/**
 * Default game mode of Silicate.
 * Spawns the on-foot character by default. The systems (van, missions, travel, puzzles) live in
 * their own subsystems and components, not here. See docs/architecture/.
 */
UCLASS()
class SILICATE_API ASilicateGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	ASilicateGameModeBase();
};
