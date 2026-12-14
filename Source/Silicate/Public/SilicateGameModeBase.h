#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "SilicateGameModeBase.generated.h"

/**
 * Mode de jeu par défaut de Silicate.
 * Volontairement vide : les systèmes (van, missions, trajets, puzzles) vivent dans
 * leurs propres sous-systèmes et composants, pas ici. Voir docs/architecture/.
 */
UCLASS()
class SILICATE_API ASilicateGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	ASilicateGameModeBase();
};
