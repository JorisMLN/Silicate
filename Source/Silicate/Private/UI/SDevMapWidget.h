#pragma once

#include "CoreMinimal.h"
#include "Widgets/SLeafWidget.h"
#include "Styling/SlateBrush.h"

class UDevMapSubsystem;

/**
 * Slate widget of the dev map: draws the top-down landscape texture, an arrow
 * for the player's vehicle and its coordinates. Everything is read from the
 * subsystem at paint time, so there is no Tick.
 */
class SDevMapWidget : public SLeafWidget
{
public:
	SLATE_BEGIN_ARGS(SDevMapWidget) {}
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs, UDevMapSubsystem* InOwner);

	// SWidget
	virtual int32 OnPaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect,
		FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& InWidgetStyle,
		bool bParentEnabled) const override;
	virtual FVector2D ComputeDesiredSize(float LayoutScaleMultiplier) const override;

private:
	/** Size of the map on screen, keeping the aspect ratio of the area. */
	FVector2D GetMapSize() const;

	TWeakObjectPtr<UDevMapSubsystem> Owner;
	FSlateBrush MapBrush;
};
