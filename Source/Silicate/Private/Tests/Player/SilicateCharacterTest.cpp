#include "Misc/AutomationTest.h"
#include "Player/SilicateCharacter.h"
#include "Interaction/InteractionComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "SilicateGameModeBase.h"

#if WITH_DEV_AUTOMATION_TESTS

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSilicateCharacterDefaultsTest, "Silicate.Player.CharacterDefaults",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSilicateCharacterDefaultsTest::RunTest(const FString& Parameters)
{
	const ASilicateCharacter* Character = GetDefault<ASilicateCharacter>();
	if (!TestNotNull(TEXT("Character class is registered"), Character))
	{
		return false;
	}

	TestNotNull(TEXT("Has a first-person camera"), Character->GetFirstPersonCamera());
	TestNotNull(TEXT("Has an interaction component"), Character->GetInteractionComponent());
	TestTrue(TEXT("Can jump"), Character->GetCharacterMovement()->JumpZVelocity > 0.f);
	TestTrue(TEXT("Can walk"), Character->GetCharacterMovement()->MaxWalkSpeed > 0.f);
	TestTrue(TEXT("Camera follows the controller"), Character->GetFirstPersonCamera()->bUsePawnControlRotation);

	const ASilicateGameModeBase* GameMode = GetDefault<ASilicateGameModeBase>();
	TestEqual(TEXT("The game mode spawns the on-foot character"), GameMode->DefaultPawnClass.Get(), ASilicateCharacter::StaticClass());
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
