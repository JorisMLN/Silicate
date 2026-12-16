#pragma once

#include "CoreMinimal.h"

/**
 * Pure model of the top-down map used by the dev minimap (see
 * docs/architecture/world.md, "Dev map"). No world, no actor, no rendering:
 * it only converts between world coordinates and map coordinates.
 *
 * Convention (the same as the top-down capture camera):
 *   - world -Y is "up" on the map (north),
 *   - world +X is "right" on the map (east),
 *   - UV (0,0) is the top-left corner, UV (1,1) the bottom-right corner.
 */
struct SILICATE_API FMapProjection
{
	/** Builds a projection from the X/Y extent of a world-space box. Invalid if the box is empty. */
	static FMapProjection FromWorldBounds(const FBox& WorldBounds);

	bool IsValid() const { return bValid; }

	/** Extent along world X (map width) and world Y (map height), in world units. */
	double GetSizeX() const { return MaxX - MinX; }
	double GetSizeY() const { return MaxY - MinY; }

	/** Centre of the mapped area, in world units. */
	FVector2D GetCenter() const { return FVector2D((MinX + MaxX) * 0.5, (MinY + MaxY) * 0.5); }

	/** Width of the orthographic capture, in world units (map width = world X extent). */
	double GetOrthoWidth() const { return GetSizeX(); }

	/** Lowest and highest altitude of the mapped area, in world units. */
	double GetMinZ() const { return MinZ; }
	double GetMaxZ() const { return MaxZ; }

	/**
	 * Size in pixels of a render target covering the area with the same aspect
	 * ratio, the longest side being MaxSide.
	 */
	FIntPoint ComputeTargetSize(int32 MaxSide) const;

	/** World location to map UV. The result may be outside [0,1] if the point is off the map. */
	FVector2D WorldToUV(const FVector& WorldLocation) const;

	/** Map UV back to world X/Y. */
	FVector2D UVToWorldXY(const FVector2D& UV) const;

	/** True if the UV lies inside the map. */
	static bool IsInsideMap(const FVector2D& UV);

	/**
	 * Heading of an actor as a clockwise angle from "up" on the map, in degrees.
	 * With this convention it is the world yaw plus 90 degrees.
	 */
	static float WorldYawToMapAngleDegrees(float WorldYawDegrees);

private:
	double MinX = 0.0;
	double MinY = 0.0;
	double MaxX = 0.0;
	double MaxY = 0.0;
	double MinZ = 0.0;
	double MaxZ = 0.0;
	bool bValid = false;
};
