#include "World/MapProjection.h"

FMapProjection FMapProjection::FromWorldBounds(const FBox& WorldBounds)
{
	FMapProjection Result;
	if (!WorldBounds.IsValid)
	{
		return Result;
	}

	Result.MinX = WorldBounds.Min.X;
	Result.MinY = WorldBounds.Min.Y;
	Result.MaxX = WorldBounds.Max.X;
	Result.MaxY = WorldBounds.Max.Y;
	Result.MinZ = WorldBounds.Min.Z;
	Result.MaxZ = WorldBounds.Max.Z;
	Result.bValid = Result.GetSizeX() > UE_KINDA_SMALL_NUMBER && Result.GetSizeY() > UE_KINDA_SMALL_NUMBER;
	return Result;
}

FIntPoint FMapProjection::ComputeTargetSize(int32 MaxSide) const
{
	if (!bValid || MaxSide < 1)
	{
		return FIntPoint(1, 1);
	}

	const double SizeX = GetSizeX(); // map width
	const double SizeY = GetSizeY(); // map height
	const double Longest = FMath::Max(SizeX, SizeY);
	const double Scale = static_cast<double>(MaxSide) / Longest;

	const int32 Width = FMath::Max(1, FMath::RoundToInt(SizeX * Scale));
	const int32 Height = FMath::Max(1, FMath::RoundToInt(SizeY * Scale));
	return FIntPoint(Width, Height);
}

FVector2D FMapProjection::WorldToUV(const FVector& WorldLocation) const
{
	if (!bValid)
	{
		return FVector2D::ZeroVector;
	}

	const double U = (WorldLocation.X - MinX) / GetSizeX();
	const double V = (WorldLocation.Y - MinY) / GetSizeY();
	return FVector2D(U, V);
}

FVector2D FMapProjection::UVToWorldXY(const FVector2D& UV) const
{
	if (!bValid)
	{
		return FVector2D::ZeroVector;
	}

	const double X = MinX + UV.X * GetSizeX();
	const double Y = MinY + UV.Y * GetSizeY();
	return FVector2D(X, Y);
}

bool FMapProjection::IsInsideMap(const FVector2D& UV)
{
	return UV.X >= 0.0 && UV.X <= 1.0 && UV.Y >= 0.0 && UV.Y <= 1.0;
}

float FMapProjection::WorldYawToMapAngleDegrees(float WorldYawDegrees)
{
	return FRotator::NormalizeAxis(WorldYawDegrees + 90.f);
}
