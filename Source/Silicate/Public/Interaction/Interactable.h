#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Interactable.generated.h"

/**
 * Anything the player can look at and "use" with the interaction button:
 * a switch, a door, a dish console, a repair station...
 *
 * Implement it in C++ (override the *_Implementation functions) or in a
 * Blueprint (Class Settings > Interfaces > Interactable).
 * The player's UInteractionComponent only talks to this interface, so
 * systems never depend on each other directly.
 */
UINTERFACE(BlueprintType)
class SILICATE_API UInteractable : public UInterface
{
	GENERATED_BODY()
};

class SILICATE_API IInteractable
{
	GENERATED_BODY()

public:
	/** Whether the object can be used right now (e.g. a locked door cannot). */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	bool CanInteract(AActor* Interactor);

	/** Short text shown while the player looks at it (e.g. "Open the hatch"). */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	FText GetInteractionPrompt(AActor* Interactor);

	/** Called when the player presses the interaction button on it. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	void Interact(AActor* Interactor);
};
