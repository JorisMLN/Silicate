#include "UI/SDevMapWidget.h"

#include "Engine/TextureRenderTarget2D.h"
#include "Rendering/DrawElements.h"
#include "Styling/AppStyle.h"
#include "Styling/CoreStyle.h"
#include "World/DevMapSubsystem.h"

void SDevMapWidget::Construct(const FArguments& InArgs, UDevMapSubsystem* InOwner)
{
	Owner = InOwner;

	MapBrush.DrawAs = ESlateBrushDrawType::Image;
	MapBrush.Tiling = ESlateBrushTileType::NoTile;
	if (const UTextureRenderTarget2D* RenderTarget = InOwner ? InOwner->GetRenderTarget() : nullptr)
	{
		// The subsystem owns the render target and removes this widget before it is released.
		MapBrush.SetResourceObject(const_cast<UTextureRenderTarget2D*>(RenderTarget));
		MapBrush.ImageSize = FVector2f(RenderTarget->SizeX, RenderTarget->SizeY);
	}
}

FVector2D SDevMapWidget::GetMapSize() const
{
	const UDevMapSubsystem* Subsystem = Owner.Get();
	if (!Subsystem || !Subsystem->GetProjection().IsValid())
	{
		return FVector2D(128.0, 128.0);
	}

	const FMapProjection& Projection = Subsystem->GetProjection();
	const double SizeX = Projection.GetSizeX(); // map width
	const double SizeY = Projection.GetSizeY(); // map height
	const double Scale = UDevMapSubsystem::GetDisplaySidePixels() / FMath::Max(SizeX, SizeY);
	return FVector2D(SizeX * Scale, SizeY * Scale);
}

FVector2D SDevMapWidget::ComputeDesiredSize(float LayoutScaleMultiplier) const
{
	return GetMapSize();
}

int32 SDevMapWidget::OnPaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect,
	FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& InWidgetStyle,
	bool bParentEnabled) const
{
	const UDevMapSubsystem* Subsystem = Owner.Get();
	if (!Subsystem)
	{
		return LayerId;
	}

	const FSlateBrush* WhiteBrush = FAppStyle::GetBrush("WhiteBrush");
	const FPaintGeometry PaintGeometry = AllottedGeometry.ToPaintGeometry();
	const FVector2D Size = AllottedGeometry.GetLocalSize();

	// Backdrop, then the terrain.
	FSlateDrawElement::MakeBox(OutDrawElements, LayerId, PaintGeometry, WhiteBrush, ESlateDrawEffect::None, FLinearColor(0.f, 0.f, 0.f, 0.7f));
	FSlateDrawElement::MakeBox(OutDrawElements, LayerId + 1, PaintGeometry, &MapBrush, ESlateDrawEffect::None, FLinearColor::White);

	// Frame.
	const TArray<FVector2f> Frame = {
		FVector2f(0.f, 0.f), FVector2f(Size.X, 0.f), FVector2f(Size.X, Size.Y), FVector2f(0.f, Size.Y), FVector2f(0.f, 0.f) };
	FSlateDrawElement::MakeLines(OutDrawElements, LayerId + 2, PaintGeometry, Frame, ESlateDrawEffect::None, FLinearColor(1.f, 1.f, 1.f, 0.6f), true, 1.f);

	const FSlateFontInfo Font = FCoreStyle::GetDefaultFontStyle("Bold", 10);
	const FMapProjection& Projection = Subsystem->GetProjection();

	FVector Location = FVector::ZeroVector;
	float YawDegrees = 0.f;
	if (Projection.IsValid() && Subsystem->GetPlayerLocationAndYaw(Location, YawDegrees))
	{
		FVector2D UV = Projection.WorldToUV(Location);
		const bool bInside = FMapProjection::IsInsideMap(UV);
		// Off the map: pin the arrow to the nearest edge and grey it out.
		UV.X = FMath::Clamp(UV.X, 0.0, 1.0);
		UV.Y = FMath::Clamp(UV.Y, 0.0, 1.0);

		const FVector2D Centre(UV.X * Size.X, UV.Y * Size.Y);
		const float AngleRadians = FMath::DegreesToRadians(FMapProjection::WorldYawToMapAngleDegrees(YawDegrees));
		// Clockwise from "up" on the screen.
		const FVector2D Forward(FMath::Sin(AngleRadians), -FMath::Cos(AngleRadians));
		const FVector2D Right(FMath::Cos(AngleRadians), FMath::Sin(AngleRadians));

		const FVector2D Tip = Centre + Forward * 11.0;
		const FVector2D BackLeft = Centre - Forward * 7.0 - Right * 6.0;
		const FVector2D BackRight = Centre - Forward * 7.0 + Right * 6.0;
		const FLinearColor ArrowColor = bInside ? FLinearColor(1.f, 0.25f, 0.1f, 1.f) : FLinearColor(0.6f, 0.6f, 0.6f, 1.f);

		const TArray<FVector2f> Arrow = {
			FVector2f(Tip), FVector2f(BackLeft), FVector2f(Centre - Forward * 3.0), FVector2f(BackRight), FVector2f(Tip) };
		FSlateDrawElement::MakeLines(OutDrawElements, LayerId + 3, PaintGeometry, Arrow, ESlateDrawEffect::None, ArrowColor, true, 2.5f);

		const FString Label = FString::Printf(TEXT("X %.0f  Y %.0f  Z %.0f m   hdg %.0f"),
			Location.X / 100.0, Location.Y / 100.0, Location.Z / 100.0, FRotator::ClampAxis(YawDegrees));
		FSlateDrawElement::MakeText(OutDrawElements, LayerId + 4,
			AllottedGeometry.ToOffsetPaintGeometry(FVector2D(6.0, Size.Y - 18.0)), Label, Font, ESlateDrawEffect::None, FLinearColor::White);
	}

	// Map extent and orientation.
	if (Projection.IsValid())
	{
		const FString Header = FString::Printf(TEXT("N ^   %.0f x %.0f m   Z %.0f..%.0f m"),
			Projection.GetSizeX() / 100.0, Projection.GetSizeY() / 100.0, Projection.GetMinZ() / 100.0, Projection.GetMaxZ() / 100.0);
		FSlateDrawElement::MakeText(OutDrawElements, LayerId + 4,
			AllottedGeometry.ToOffsetPaintGeometry(FVector2D(6.0, 4.0)), Header, Font, ESlateDrawEffect::None, FLinearColor::White);
	}

	return LayerId + 5;
}
