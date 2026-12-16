#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SilicateCharacter.generated.h"

class UCameraComponent;
class UInteractionComponent;
class USilicateInputConfig;
struct FInputActionValue;

/**
 * The technician on foot (not the van): first-person walking, looking,
 * jumping and using objects. All logic is here in C++; a Blueprint child
 * (BP_SilicateCharacter) only tunes values.
 */
UCLASS()
class SILICATE_API ASilicateCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ASilicateCharacter();

	UCameraComponent* GetFirstPersonCamera() const { return FirstPersonCamera; }
	UInteractionComponent* GetInteractionComponent() const { return Interaction; }

	/** Walk forward/back (Y) and right/left (X), values from -1 to 1. */
	UFUNCTION(BlueprintCallable, Category = "Character")
	void MoveInput(FVector2D Axis);

	/** Turn (X) and look up/down (Y), in input units. */
	UFUNCTION(BlueprintCallable, Category = "Character")
	void LookInput(FVector2D Axis);

protected:
	virtual void PawnClientRestart() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character")
	TObjectPtr<UCameraComponent> FirstPersonCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Interaction")
	TObjectPtr<UInteractionComponent> Interaction;

	/**
	 * Optional replacement for the default on-foot input (key bindings built in
	 * code). Leave empty to use the defaults: WASD/ZQSD + mouse, Space, E, gamepad.
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<USilicateInputConfig> InputConfigOverride;

private:
	void OnMove(const FInputActionValue& Value);
	void OnLook(const FInputActionValue& Value);
	void OnInteract();

	USilicateInputConfig* GetInputConfig();

	UPROPERTY(Transient)
	TObjectPtr<USilicateInputConfig> DefaultInputConfig;
};
