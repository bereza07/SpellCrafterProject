// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Widgets/SLeafWidget.h"

class UWidget;
class UWorld;
/**
 *
 */
class SPELLCRAFTER_API STutorialHighlight : public SLeafWidget
{
public:
	SLATE_BEGIN_ARGS(STutorialHighlight)
		: _World(nullptr)
		, _Color(FLinearColor(1.f, 0.75f, 0.15f, 1.f))
		, _Thickness(3.f)
		, _Padding(4.f)
		{}
		SLATE_ARGUMENT(UWorld*, World)
		SLATE_ARGUMENT(TArray<FName>, TargetNames)
		SLATE_ARGUMENT(FLinearColor, Color)
		SLATE_ARGUMENT(float, Thickness)
		SLATE_ARGUMENT(float, Padding)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

	static bool IsWidgetOnScreen(const UWidget* Widget);

	virtual FVector2D ComputeDesiredSize(float LayoutScaleMultiplier) const override { return FVector2D::ZeroVector; }
	virtual int32 OnPaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect,
		FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const override;

private:
	EActiveTimerReturnType Update(double InCurrentTime, float InDeltaTime);
	void ResolveTargets();

	TWeakObjectPtr<UWorld> World;
	TArray<FName> TargetNames;
	TArray<TWeakObjectPtr<UWidget>> Targets;

	FLinearColor Color;
	float Thickness = 3.f;
	float Padding = 4.f;
	float PulseSpeed = 6.f;
	double LastResolveTime = 0.0;
};
