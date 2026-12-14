// Test de fumée : vérifie que le module se charge et que la chaîne de tests fonctionne.
// Lancer : voir la section « Tests » de CLAUDE.md.

#include "Misc/AutomationTest.h"
#include "SilicateGameModeBase.h"

#if WITH_DEV_AUTOMATION_TESTS

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSilicateSmokeTest, "Silicate.Smoke.ModuleLoads",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSilicateSmokeTest::RunTest(const FString& Parameters)
{
	const UClass* GameModeClass = ASilicateGameModeBase::StaticClass();
	TestNotNull(TEXT("La classe du mode de jeu est enregistrée"), GameModeClass);
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
