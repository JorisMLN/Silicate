#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SilicateInputConfig.generated.h"

class UInputAction;
class UInputMappingContext;

/**
 * The on-foot input actions and their default key bindings, built in code so
 * that no editor asset is needed to walk around. A Blueprint can later replace
 * any action or the whole context with real IA_ / IMC_ assets.
 */
UCLASS()
class SILICATE_API USilicateInputConfig : public UObject
{
	GENERATED_BODY()

public:
	/** Creates the actions and the mapping context with the default keys. */
	static USilicateInputConfig* CreateDefault(UObject* Outer);

	UPROPERTY(BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> InteractAction;

	UPROPERTY(BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> MappingContext;

	/** Gamepad right-stick turn speed, in input units per second. */
	static constexpr float GamepadLookSpeed = 100.f;
};
