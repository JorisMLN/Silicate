#include "Misc/AutomationTest.h"
#include "Van/VehicleEntryPoint.h"
#include "Interaction/Interactable.h"
#include "Components/BoxComponent.h"

#if WITH_DEV_AUTOMATION_TESTS

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSilicateVehicleEntryDefaultsTest, "Silicate.Van.VehicleEntryDefaults",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSilicateVehicleEntryDefaultsTest::RunTest(const FString& Parameters)
{
	const UClass* EntryClass = AVehicleEntryPoint::StaticClass();
	TestTrue(TEXT("The entry point is interactable"), EntryClass->ImplementsInterface(UInteractable::StaticClass()));

	const AVehicleEntryPoint* Entry = GetDefault<AVehicleEntryPoint>();
	TestFalse(TEXT("Nobody is inside by default"), Entry->IsOccupied());

	// No vehicle assigned yet: the door must not offer to be used.
	AVehicleEntryPoint* MutableEntry = GetMutableDefault<AVehicleEntryPoint>();
	TestFalse(TEXT("A door with no vehicle cannot be used"), IInteractable::Execute_CanInteract(MutableEntry, nullptr));
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
