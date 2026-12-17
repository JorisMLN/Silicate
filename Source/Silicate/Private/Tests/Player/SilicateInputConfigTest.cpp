#include "Misc/AutomationTest.h"
#include "Player/SilicateInputConfig.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "UObject/StrongObjectPtr.h"

#if WITH_DEV_AUTOMATION_TESTS

namespace
{
	bool IsKeyMappedTo(const UInputMappingContext& Context, const FKey& Key, const UInputAction* Action)
	{
		for (const FEnhancedActionKeyMapping& Mapping : Context.GetMappings())
		{
			if (Mapping.Key == Key && Mapping.Action == Action)
			{
				return true;
			}
		}
		return false;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSilicateDefaultInputTest, "Silicate.Player.DefaultInputBindings",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSilicateDefaultInputTest::RunTest(const FString& Parameters)
{
	TStrongObjectPtr<USilicateInputConfig> Config(USilicateInputConfig::CreateDefault(GetTransientPackage()));
	if (!TestNotNull(TEXT("Config is created"), Config.Get()) || !TestNotNull(TEXT("Mapping context exists"), Config->MappingContext.Get()))
	{
		return false;
	}

	const UInputMappingContext& Context = *Config->MappingContext;

	TestTrue(TEXT("W moves"), IsKeyMappedTo(Context, EKeys::W, Config->MoveAction));
	TestTrue(TEXT("Z moves (AZERTY)"), IsKeyMappedTo(Context, EKeys::Z, Config->MoveAction));
	TestTrue(TEXT("A moves"), IsKeyMappedTo(Context, EKeys::A, Config->MoveAction));
	TestTrue(TEXT("S moves"), IsKeyMappedTo(Context, EKeys::S, Config->MoveAction));
	TestTrue(TEXT("D moves"), IsKeyMappedTo(Context, EKeys::D, Config->MoveAction));
	TestTrue(TEXT("Mouse looks"), IsKeyMappedTo(Context, EKeys::Mouse2D, Config->LookAction));
	TestTrue(TEXT("Space jumps"), IsKeyMappedTo(Context, EKeys::SpaceBar, Config->JumpAction));
	TestTrue(TEXT("E interacts"), IsKeyMappedTo(Context, EKeys::E, Config->InteractAction));

	TestEqual(TEXT("Move is a 2D axis"), Config->MoveAction->ValueType, EInputActionValueType::Axis2D);
	TestEqual(TEXT("Jump is a button"), Config->JumpAction->ValueType, EInputActionValueType::Boolean);
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
