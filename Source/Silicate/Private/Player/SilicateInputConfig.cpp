#include "Player/SilicateInputConfig.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"
#include "GameFramework/PlayerInput.h"

namespace
{
	UInputAction* MakeAction(UObject* Outer, const TCHAR* Name, EInputActionValueType Type)
	{
		UInputAction* Action = NewObject<UInputAction>(Outer, Name);
		Action->ValueType = Type;
		return Action;
	}

	// Moves a single key's value onto the Y axis (W/S: forward/back).
	UInputModifierSwizzleAxis* MakeSwizzleToY(UObject* Outer)
	{
		UInputModifierSwizzleAxis* Swizzle = NewObject<UInputModifierSwizzleAxis>(Outer);
		Swizzle->Order = EInputAxisSwizzle::YXZ;
		return Swizzle;
	}

	UInputModifierNegate* MakeNegate(UObject* Outer, bool bX, bool bY)
	{
		UInputModifierNegate* Negate = NewObject<UInputModifierNegate>(Outer);
		Negate->bX = bX;
		Negate->bY = bY;
		Negate->bZ = false;
		return Negate;
	}

	void MapKey(UInputMappingContext* Context, UInputAction* Action, const FKey& Key, const TArray<UInputModifier*>& Modifiers = {})
	{
		FEnhancedActionKeyMapping& Mapping = Context->MapKey(Action, Key);
		for (UInputModifier* Modifier : Modifiers)
		{
			Mapping.Modifiers.Add(Modifier);
		}
	}
}

USilicateInputConfig* USilicateInputConfig::CreateDefault(UObject* Outer)
{
	USilicateInputConfig* Config = NewObject<USilicateInputConfig>(Outer);

	Config->MoveAction = MakeAction(Config, TEXT("IA_Move"), EInputActionValueType::Axis2D);
	Config->LookAction = MakeAction(Config, TEXT("IA_Look"), EInputActionValueType::Axis2D);
	Config->JumpAction = MakeAction(Config, TEXT("IA_Jump"), EInputActionValueType::Boolean);
	Config->InteractAction = MakeAction(Config, TEXT("IA_Interact"), EInputActionValueType::Boolean);

	UInputMappingContext* Context = NewObject<UInputMappingContext>(Config, TEXT("IMC_OnFoot"));
	Config->MappingContext = Context;

	// Move: X = right, Y = forward. QWERTY and AZERTY (ZQSD) both work.
	MapKey(Context, Config->MoveAction, EKeys::D);
	MapKey(Context, Config->MoveAction, EKeys::A, { MakeNegate(Context, true, false) });
	MapKey(Context, Config->MoveAction, EKeys::W, { MakeSwizzleToY(Context) });
	MapKey(Context, Config->MoveAction, EKeys::S, { MakeSwizzleToY(Context), MakeNegate(Context, false, true) });
	MapKey(Context, Config->MoveAction, EKeys::Z, { MakeSwizzleToY(Context) });
	MapKey(Context, Config->MoveAction, EKeys::Q, { MakeNegate(Context, true, false) });
	MapKey(Context, Config->MoveAction, EKeys::Gamepad_Left2D);

	// Look: mouse up = look up, so Y is negated (Unreal's positive pitch looks down).
	MapKey(Context, Config->LookAction, EKeys::Mouse2D, { MakeNegate(Context, false, true) });

	UInputModifierScaleByDeltaTime* DeltaTime = NewObject<UInputModifierScaleByDeltaTime>(Context);
	UInputModifierScalar* Scalar = NewObject<UInputModifierScalar>(Context);
	Scalar->Scalar = FVector(GamepadLookSpeed);
	MapKey(Context, Config->LookAction, EKeys::Gamepad_Right2D, { MakeNegate(Context, false, true), DeltaTime, Scalar });

	MapKey(Context, Config->JumpAction, EKeys::SpaceBar);
	MapKey(Context, Config->JumpAction, EKeys::Gamepad_FaceButton_Bottom);

	MapKey(Context, Config->InteractAction, EKeys::E);
	MapKey(Context, Config->InteractAction, EKeys::Gamepad_FaceButton_Left);

	return Config;
}
