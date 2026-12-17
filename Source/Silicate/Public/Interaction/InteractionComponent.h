#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InteractionComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnInteractionFocusChanged, AActor*, FocusedActor, const FText&, Prompt);

/**
 * Lets a pawn look at and use IInteractable actors.
 *
 * Several times per second (a timer, not Tick) it traces from the pawn's view
 * and remembers the interactable being looked at. UI listens to
 * OnFocusChanged to show or hide the prompt; the input calls TryInteract.
 */
UCLASS(ClassGroup = (Silicate), meta = (BlueprintSpawnableComponent))
class SILICATE_API UInteractionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UInteractionComponent();

	/** Uses the focused object. Returns true if an interaction happened. */
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	bool TryInteract();

	UFUNCTION(BlueprintPure, Category = "Interaction")
	AActor* GetFocusedActor() const { return FocusedActor.Get(); }

	/** Fired when the looked-at interactable changes (null actor = nothing to use). */
	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnInteractionFocusChanged OnFocusChanged;

	/** How far the player can reach, in cm. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Interaction", meta = (ClampMin = "50"))
	float InteractionDistance = 300.f;

	/** Seconds between two looks for a target. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Interaction", meta = (ClampMin = "0.02"))
	float FocusUpdateInterval = 0.1f;

	/** Trace channel used to find objects. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Interaction")
	TEnumAsByte<ECollisionChannel> TraceChannel = ECC_Visibility;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	void UpdateFocus();
	void SetFocus(AActor* NewFocus);

	UPROPERTY(Transient)
	TWeakObjectPtr<AActor> FocusedActor;

	FTimerHandle FocusTimer;
};
