#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "World/MapProjection.h"
#include "DevMapSubsystem.generated.h"

class ASceneCapture2D;
class UTextureRenderTarget2D;
class SWidget;

/**
 * Dev tool: a small window showing a top-down map of the landscape and the
 * player's position on it. Not part of the shipped game.
 *
 * The map is not a baked image: when the world begins play, the subsystem
 * finds the Landscape actors, takes their real bounds and photographs them
 * with a top-down orthographic scene capture. A terrain regenerated from a new
 * heightmap is therefore picked up automatically.
 *
 * Controls: key M toggles the window; console commands
 * `Silicate.DevMap.Toggle` and `Silicate.DevMap.Refresh`.
 * Design notes: docs/architecture/world.md ("Dev map").
 */
UCLASS()
class SILICATE_API UDevMapSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	// UWorldSubsystem
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;
	virtual void Deinitialize() override;

	/** Shows or hides the window. */
	void SetMapVisible(bool bVisible);
	void ToggleMapVisible();

	/** Photographs the landscape again (e.g. after the terrain changed or streamed in). */
	void RefreshCapture();

	/** Current location and yaw of the player's vehicle (or pawn). False if there is none. */
	bool GetPlayerLocationAndYaw(FVector& OutLocation, float& OutYawDegrees) const;

	const FMapProjection& GetProjection() const { return Projection; }
	UTextureRenderTarget2D* GetRenderTarget() const { return RenderTarget; }

	/** Longest side of the window on screen, in pixels (CVar Silicate.DevMap.SizePx). */
	static float GetDisplaySidePixels();

private:
	/** Looks for the landscape and builds the capture. Retries while the landscape is not loaded. */
	void TryBuildMap();
	void BuildMap(const FBox& LandscapeBounds, const TArray<AActor*>& LandscapeActors);
	void BindToggleKey();
	void ShowWindow();
	void HideWindow();

	UPROPERTY(Transient)
	TObjectPtr<UTextureRenderTarget2D> RenderTarget;

	UPROPERTY(Transient)
	TObjectPtr<ASceneCapture2D> CaptureActor;

	FMapProjection Projection;
	TSharedPtr<SWidget> ViewportWidget;
	FTimerHandle BuildRetryTimer;
	FTimerHandle RecaptureTimer;
	int32 BuildAttempts = 0;
	bool bKeyBound = false;
	bool bWantVisible = false;
};
