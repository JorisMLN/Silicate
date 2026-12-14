// Smoke test: checks that the module loads and that the test pipeline works.
// Run: see the "Build and test" section of CLAUDE.md.

#include "Misc/AutomationTest.h"
#include "SilicateGameModeBase.h"

#if WITH_DEV_AUTOMATION_TESTS

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSilicateSmokeTest, "Silicate.Smoke.ModuleLoads",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSilicateSmokeTest::RunTest(const FString& Parameters)
{
	const UClass* GameModeClass = ASilicateGameModeBase::StaticClass();
	TestNotNull(TEXT("The game mode class is registered"), GameModeClass);
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
