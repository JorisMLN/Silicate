#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interaction/Interactable.h"
#include "VehicleEntryPoint.generated.h"

class ACharacter;
class APlayerController;
class UBoxComponent;
class UInputAction;
class UInputMappingContext;
class USceneComponent;
struct FInputActionValue;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnVehicleOccupantChanged, ACharacter*, Character);

/**
 * A door the player uses to get into a vehicle, and the key that gets them out.
 *
 * Place it in the map next to the vehicle's door (or attach it to the vehicle in
 * the Outliner so it follows), set Vehicle, and move ExitPoint to where the
 * player should stand after getting out. Looking at the box and pressing the
 * interaction button (E) makes the player drive. While driving, the same button
 * puts them back on foot at ExitPoint.
 *
 * The exit key is handled here, not in the vehicle, so any vehicle Blueprint
 * works unchanged.
 */
UCLASS()
class SILICATE_API AVehicleEntryPoint : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	AVehicleEntryPoint();

	// IInteractable
	virtual bool CanInteract_Implementation(AActor* Interactor) override;
	virtual FText GetInteractionPrompt_Implementation(AActor* Interactor) override;
	virtual void Interact_Implementation(AActor* Interactor) override;

	/** Puts the player back on foot at ExitPoint. Does nothing if nobody is inside. */
	UFUNCTION(BlueprintCallable, Category = "Vehicle")
	void ExitVehicle();

	UFUNCTION(BlueprintPure, Category = "Vehicle")
	bool IsOccupied() const { return Occupant.IsValid(); }

	UPROPERTY(BlueprintAssignable, Category = "Vehicle")
	FOnVehicleOccupantChanged OnVehicleEntered;

	UPROPERTY(BlueprintAssignable, Category = "Vehicle")
	FOnVehicleOccupantChanged OnVehicleExited;

protected:
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** The vehicle the player takes control of. */
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Vehicle")
	TObjectPtr<APawn> Vehicle;

	/** Text shown while the player looks at the door. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle")
	FText EnterPrompt;

	/** Area the player must look at to get in (blocks the interaction trace). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle")
	TObjectPtr<UBoxComponent> InteractionBox;

	/** Where the player stands after getting out (the arrow shows the facing). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle")
	TObjectPtr<USceneComponent> ExitPoint;

private:
	void OnExitPressed(const FInputActionValue& Value);
	void StartListeningForExit(APlayerController* PC);
	void StopListeningForExit(APlayerController* PC);

	TWeakObjectPtr<ACharacter> Occupant;
	TWeakObjectPtr<APlayerController> OccupantController;

	UPROPERTY(Transient)
	TObjectPtr<UInputAction> ExitAction;

	UPROPERTY(Transient)
	TObjectPtr<UInputMappingContext> ExitContext;

	bool bExitBound = false;
};
