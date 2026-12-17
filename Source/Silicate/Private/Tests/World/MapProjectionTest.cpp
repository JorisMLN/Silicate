// Tests of the pure map model used by the dev minimap.

#include "Misc/AutomationTest.h"
#include "World/MapProjection.h"

#if WITH_DEV_AUTOMATION_TESTS

namespace
{
	// 2 km along X (east), 1 km along Y (south), in world units (cm).
	FBox MakeTestBounds()
	{
		return FBox(FVector(0.0, 0.0, -3000.0), FVector(200000.0, 100000.0, 5000.0));
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMapProjectionInvalidBoundsTest, "Silicate.World.MapProjection.InvalidBounds",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FMapProjectionInvalidBoundsTest::RunTest(const FString& Parameters)
{
	const FMapProjection FromEmpty = FMapProjection::FromWorldBounds(FBox(ForceInit));
	TestFalse(TEXT("An empty box gives an invalid projection"), FromEmpty.IsValid());

	const FMapProjection Flat = FMapProjection::FromWorldBounds(FBox(FVector(0, 0, 0), FVector(0, 100, 0)));
	TestFalse(TEXT("A box with no extent along X gives an invalid projection"), Flat.IsValid());
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMapProjectionCornersTest, "Silicate.World.MapProjection.Corners",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FMapProjectionCornersTest::RunTest(const FString& Parameters)
{
	const FMapProjection Map = FMapProjection::FromWorldBounds(MakeTestBounds());
	TestTrue(TEXT("The projection is valid"), Map.IsValid());

	// Min X / Min Y is the top-left corner of the map (-Y is up).
	const FVector2D TopLeft = Map.WorldToUV(FVector(0.0, 0.0, 0.0));
	TestTrue(TEXT("World (minX, minY) is the top-left corner"), TopLeft.Equals(FVector2D(0.0, 0.0), UE_KINDA_SMALL_NUMBER));

	const FVector2D BottomRight = Map.WorldToUV(FVector(200000.0, 100000.0, 0.0));
	TestTrue(TEXT("World (maxX, maxY) is the bottom-right corner"), BottomRight.Equals(FVector2D(1.0, 1.0), UE_KINDA_SMALL_NUMBER));

	const FVector2D Centre = Map.WorldToUV(FVector(100000.0, 50000.0, 1234.0));
	TestTrue(TEXT("The centre of the area is the centre of the map, whatever the altitude"), Centre.Equals(FVector2D(0.5, 0.5), UE_KINDA_SMALL_NUMBER));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMapProjectionRoundTripTest, "Silicate.World.MapProjection.RoundTrip",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FMapProjectionRoundTripTest::RunTest(const FString& Parameters)
{
	const FMapProjection Map = FMapProjection::FromWorldBounds(MakeTestBounds());
	const FVector World(123456.0, 7890.0, 0.0);

	const FVector2D UV = Map.WorldToUV(World);
	const FVector2D Back = Map.UVToWorldXY(UV);
	TestTrue(TEXT("UV back to world gives the original X/Y"), Back.Equals(FVector2D(World.X, World.Y), 0.01));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMapProjectionSizeTest, "Silicate.World.MapProjection.TargetSize",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FMapProjectionSizeTest::RunTest(const FString& Parameters)
{
	const FMapProjection Map = FMapProjection::FromWorldBounds(MakeTestBounds());

	// Map is 2x wider (X) than tall (Y): longest side is the width.
	const FIntPoint Size = Map.ComputeTargetSize(1024);
	TestEqual(TEXT("Width follows the X extent"), Size.X, 1024);
	TestEqual(TEXT("Height follows the Y extent"), Size.Y, 512);

	TestEqual(TEXT("Ortho width is the X extent"), Map.GetOrthoWidth(), 200000.0);
	TestEqual(TEXT("Lowest altitude of the area"), Map.GetMinZ(), -3000.0);
	TestEqual(TEXT("Highest altitude of the area"), Map.GetMaxZ(), 5000.0);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMapProjectionInsideTest, "Silicate.World.MapProjection.Inside",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FMapProjectionInsideTest::RunTest(const FString& Parameters)
{
	const FMapProjection Map = FMapProjection::FromWorldBounds(MakeTestBounds());

	TestTrue(TEXT("A point in the area is inside"), FMapProjection::IsInsideMap(Map.WorldToUV(FVector(1000.0, 1000.0, 0.0))));
	TestFalse(TEXT("A point past maxX is outside"), FMapProjection::IsInsideMap(Map.WorldToUV(FVector(300000.0, 1000.0, 0.0))));
	TestFalse(TEXT("A point before minY is outside"), FMapProjection::IsInsideMap(Map.WorldToUV(FVector(1000.0, -5000.0, 0.0))));

	TestEqual(TEXT("World yaw -90 is north"), FMapProjection::WorldYawToMapAngleDegrees(-90.f), 0.f);
	TestEqual(TEXT("World yaw 0 is east"), FMapProjection::WorldYawToMapAngleDegrees(0.f), 90.f);
	TestEqual(TEXT("Heading is normalised to [-180, 180]"), FMapProjection::WorldYawToMapAngleDegrees(180.f), -90.f);
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
