#include "World/DevMapSubsystem.h"

#include "Components/SceneCaptureComponent2D.h"
#include "Engine/GameViewportClient.h"
#include "Engine/SceneCapture2D.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "HAL/IConsoleManager.h"
#include "InputCoreTypes.h"
#include "Components/InputComponent.h"
#include "LandscapeInfo.h"
#include "LandscapeProxy.h"
#include "TimerManager.h"
#include "UI/SDevMapWidget.h"
#include "Widgets/Layout/SBox.h"

DEFINE_LOG_CATEGORY_STATIC(LogDevMap, Log, All);

namespace
{
	TAutoConsoleVariable<int32> CVarDevMapAutoShow(
		TEXT("Silicate.DevMap.AutoShow"), 1,
		TEXT("Show the dev map window when Play starts (1) or wait for the M key (0)."),
		ECVF_Default);

	TAutoConsoleVariable<int32> CVarDevMapSizePx(
		TEXT("Silicate.DevMap.SizePx"), 420,
		TEXT("Longest side of the dev map window on screen, in pixels."),
		ECVF_Default);

	TAutoConsoleVariable<int32> CVarDevMapResolution(
		TEXT("Silicate.DevMap.Resolution"), 2048,
		TEXT("Longest side of the dev map texture, in pixels. Read when the map is built."),
		ECVF_Default);

	constexpr int32 MaxBuildAttempts = 20;
	constexpr float BuildRetryIntervalSeconds = 1.0f;
	// Camera height above the highest point of the landscape, in world units (cm).
	constexpr double CaptureHeightMargin = 1000.0;

	UDevMapSubsystem* GetSubsystem(UWorld* World)
	{
		return World ? World->GetSubsystem<UDevMapSubsystem>() : nullptr;
	}

	FAutoConsoleCommandWithWorld ToggleCommand(
		TEXT("Silicate.DevMap.Toggle"),
		TEXT("Shows or hides the dev map window."),
		FConsoleCommandWithWorldDelegate::CreateLambda([](UWorld* World)
		{
			if (UDevMapSubsystem* Subsystem = GetSubsystem(World))
			{
				Subsystem->ToggleMapVisible();
			}
		}));

	FAutoConsoleCommandWithWorld RefreshCommand(
		TEXT("Silicate.DevMap.Refresh"),
		TEXT("Photographs the landscape again for the dev map."),
		FConsoleCommandWithWorldDelegate::CreateLambda([](UWorld* World)
		{
			if (UDevMapSubsystem* Subsystem = GetSubsystem(World))
			{
				Subsystem->RefreshCapture();
			}
		}));
}

bool UDevMapSubsystem::ShouldCreateSubsystem(UObject* Outer) const
{
#if UE_BUILD_SHIPPING
	return false;
#else
	const UWorld* World = Cast<UWorld>(Outer);
	return World && World->IsGameWorld() && World->GetNetMode() != NM_DedicatedServer;
#endif
}

void UDevMapSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);

	bWantVisible = CVarDevMapAutoShow.GetValueOnGameThread() != 0;
	BuildAttempts = 0;
	TryBuildMap();
}

void UDevMapSubsystem::Deinitialize()
{
	HideWindow();

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(BuildRetryTimer);
		World->GetTimerManager().ClearTimer(RecaptureTimer);
	}
	if (IsValid(CaptureActor))
	{
		CaptureActor->Destroy();
	}
	CaptureActor = nullptr;
	RenderTarget = nullptr;

	Super::Deinitialize();
}

void UDevMapSubsystem::TryBuildMap()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	// The toggle key does not depend on the landscape: bind it as soon as a controller exists.
	BindToggleKey();

	// Landscape proxies can stream in (World Partition): look again until some are loaded.
	FBox Bounds(ForceInit);
	TArray<AActor*> LandscapeActors;
	for (TActorIterator<ALandscapeProxy> It(World); It; ++It)
	{
		ALandscapeProxy* Proxy = *It;
		FBox ProxyBounds(ForceInit);
		if (const ULandscapeInfo* Info = Proxy->GetLandscapeInfo())
		{
			ProxyBounds = Info->GetCompleteBounds();
		}
		if (!ProxyBounds.IsValid)
		{
			ProxyBounds = Proxy->GetComponentsBoundingBox();
		}
		if (ProxyBounds.IsValid)
		{
			Bounds += ProxyBounds;
			LandscapeActors.Add(Proxy);
		}
	}

	if (!Bounds.IsValid)
	{
		if (++BuildAttempts < MaxBuildAttempts)
		{
			World->GetTimerManager().SetTimer(BuildRetryTimer, this, &UDevMapSubsystem::TryBuildMap, BuildRetryIntervalSeconds, false);
		}
		else
		{
			UE_LOG(LogDevMap, Warning, TEXT("Dev map: no landscape found in this level, nothing to map."));
		}
		return;
	}

	BuildMap(Bounds, LandscapeActors);
}

void UDevMapSubsystem::BuildMap(const FBox& LandscapeBounds, const TArray<AActor*>& LandscapeActors)
{
	UWorld* World = GetWorld();
	Projection = FMapProjection::FromWorldBounds(LandscapeBounds);
	if (!World || !Projection.IsValid())
	{
		return;
	}

	const int32 MaxSide = FMath::Clamp(CVarDevMapResolution.GetValueOnGameThread(), 256, 8192);
	const FIntPoint TargetSize = Projection.ComputeTargetSize(MaxSide);

	if (!RenderTarget)
	{
		RenderTarget = NewObject<UTextureRenderTarget2D>(this);
		RenderTarget->RenderTargetFormat = RTF_RGBA8;
		RenderTarget->ClearColor = FLinearColor::Black;
		RenderTarget->bAutoGenerateMips = false;
	}
	RenderTarget->InitAutoFormat(TargetSize.X, TargetSize.Y);
	RenderTarget->UpdateResourceImmediate(true);

	const FVector2D Centre = Projection.GetCenter();
	const FVector CameraLocation(Centre.X, Centre.Y, LandscapeBounds.Max.Z + CaptureHeightMargin);
	// Pitch -90: the camera looks down. Yaw -90 makes world -Y the image top, +X the right.
	const FRotator CameraRotation(-90.0, -90.0, 0.0);

	if (!IsValid(CaptureActor))
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.ObjectFlags |= RF_Transient;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		CaptureActor = World->SpawnActor<ASceneCapture2D>(CameraLocation, CameraRotation, SpawnParams);
	}
	if (!CaptureActor)
	{
		UE_LOG(LogDevMap, Warning, TEXT("Dev map: could not spawn the capture camera."));
		return;
	}
	CaptureActor->SetActorLocationAndRotation(CameraLocation, CameraRotation);

	USceneCaptureComponent2D* Capture = CaptureActor->GetCaptureComponent2D();
	Capture->ProjectionType = ECameraProjectionMode::Orthographic;
	Capture->OrthoWidth = static_cast<float>(Projection.GetOrthoWidth());
	Capture->CaptureSource = ESceneCaptureSource::SCS_FinalColorLDR;
	Capture->TextureTarget = RenderTarget;
	Capture->bCaptureEveryFrame = false;
	Capture->bCaptureOnMovement = false;
	Capture->bAlwaysPersistRenderingState = true;

	// Only the terrain: no trucks, props, sky, fog.
	Capture->PrimitiveRenderMode = ESceneCapturePrimitiveRenderMode::PRM_UseShowOnlyList;
	Capture->ShowOnlyActors.Reset();
	for (AActor* Landscape : LandscapeActors)
	{
		Capture->ShowOnlyActors.Add(Landscape);
	}
	Capture->ShowFlags.SetAtmosphere(false);
	Capture->ShowFlags.SetFog(false);
	Capture->ShowFlags.SetVolumetricFog(false);
	Capture->ShowFlags.SetBloom(false);
	Capture->ShowFlags.SetEyeAdaptation(false);

	UE_LOG(LogDevMap, Log, TEXT("Dev map: %d landscape actor(s), %.0f x %.0f m, texture %d x %d."),
		LandscapeActors.Num(), Projection.GetSizeX() / 100.0, Projection.GetSizeY() / 100.0, TargetSize.X, TargetSize.Y);
	UE_LOG(LogDevMap, Log, TEXT("Dev map: terrain height from %.1f m to %.1f m."),
		Projection.GetMinZ() / 100.0, Projection.GetMaxZ() / 100.0);

	RefreshCapture();

	// Landscape textures and LODs stream in after the first frame: photograph again a bit later.
	World->GetTimerManager().SetTimer(RecaptureTimer, this, &UDevMapSubsystem::RefreshCapture, 2.0f, false);

	if (bWantVisible)
	{
		ShowWindow();
	}
}

void UDevMapSubsystem::RefreshCapture()
{
	if (!IsValid(CaptureActor))
	{
		// The landscape was not found yet, or the map was never built: build it now.
		BuildAttempts = 0;
		TryBuildMap();
		return;
	}
	if (USceneCaptureComponent2D* Capture = CaptureActor->GetCaptureComponent2D())
	{
		Capture->CaptureScene();
	}
}

void UDevMapSubsystem::SetMapVisible(bool bVisible)
{
	bWantVisible = bVisible;
	if (bVisible)
	{
		ShowWindow();
	}
	else
	{
		HideWindow();
	}
}

void UDevMapSubsystem::ToggleMapVisible()
{
	SetMapVisible(!ViewportWidget.IsValid());
}

void UDevMapSubsystem::ShowWindow()
{
	if (ViewportWidget.IsValid() || !RenderTarget || !Projection.IsValid())
	{
		return;
	}

	UWorld* World = GetWorld();
	UGameViewportClient* Viewport = World ? World->GetGameViewport() : nullptr;
	if (!Viewport)
	{
		return;
	}

	ViewportWidget =
		SNew(SBox)
		.Visibility(EVisibility::HitTestInvisible) // never steals mouse or keyboard input
		.HAlign(HAlign_Right)
		.VAlign(VAlign_Top)
		.Padding(FMargin(0.f, 16.f, 16.f, 0.f))
		[
			SNew(SDevMapWidget, this)
		];
	Viewport->AddViewportWidgetContent(ViewportWidget.ToSharedRef(), 100);
}

void UDevMapSubsystem::HideWindow()
{
	if (!ViewportWidget.IsValid())
	{
		return;
	}

	const UWorld* World = GetWorld();
	if (UGameViewportClient* Viewport = World ? World->GetGameViewport() : nullptr)
	{
		Viewport->RemoveViewportWidgetContent(ViewportWidget.ToSharedRef());
	}
	ViewportWidget.Reset();
}

void UDevMapSubsystem::BindToggleKey()
{
	if (bKeyBound)
	{
		return;
	}

	const UWorld* World = GetWorld();
	APlayerController* Controller = World ? World->GetFirstPlayerController() : nullptr;
	if (!Controller || !Controller->InputComponent)
	{
		return;
	}

	FInputKeyBinding& Binding = Controller->InputComponent->BindKey(EKeys::M, IE_Pressed, this, &UDevMapSubsystem::ToggleMapVisible);
	Binding.bConsumeInput = false;
	bKeyBound = true;
}

bool UDevMapSubsystem::GetPlayerLocationAndYaw(FVector& OutLocation, float& OutYawDegrees) const
{
	const UWorld* World = GetWorld();
	const APlayerController* Controller = World ? World->GetFirstPlayerController() : nullptr;
	if (!Controller)
	{
		return false;
	}

	// The possessed pawn (the pickup when driving); fall back to whatever the camera follows.
	const AActor* Target = Controller->GetPawn();
	if (!Target)
	{
		Target = Controller->GetViewTarget();
	}
	if (!Target)
	{
		return false;
	}

	OutLocation = Target->GetActorLocation();
	OutYawDegrees = Target->GetActorRotation().Yaw;
	return true;
}

float UDevMapSubsystem::GetDisplaySidePixels()
{
	return static_cast<float>(FMath::Clamp(CVarDevMapSizePx.GetValueOnAnyThread(), 128, 1600));
}
