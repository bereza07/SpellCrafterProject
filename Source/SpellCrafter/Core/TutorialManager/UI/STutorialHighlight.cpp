// Fill out your copyright notice in the Description page of Project Settings.


#include "STutorialHighlight.h"

#include "Components/Widget.h"
#include "Engine/World.h"
#include "Framework/Application/SlateApplication.h"
#include "SpellCrafter/Core/TutorialManager/TutorialManager.h"
#include "Widgets/Layout/SWidgetSwitcher.h"

void STutorialHighlight::Construct(const FArguments& InArgs)
{
	World = InArgs._World;
	TargetNames = InArgs._TargetNames;
	Color = InArgs._Color;
	Thickness = InArgs._Thickness;
	Padding = InArgs._Padding;

	SetVisibility(EVisibility::HitTestInvisible);
	ResolveTargets();
	RegisterActiveTimer(0.f, FWidgetActiveTimerDelegate::CreateSP(this, &STutorialHighlight::Update));
}

bool STutorialHighlight::IsWidgetOnScreen(const UWidget* Widget)
{
	if (!Widget || !Widget->IsVisible())
		return false;

	TSharedPtr<SWidget> Child = Widget->GetCachedWidget();

	if (!Child.IsValid())
		return false;

	if (!FSlateApplication::Get().FindWidgetWindow(Child.ToSharedRef()).IsValid())
		return false;

	if (Widget->GetCachedGeometry().GetLocalSize().IsNearlyZero())
		return false;

	static const FName SwitcherType(TEXT("SWidgetSwitcher"));

	TSharedPtr<SWidget> Parent = Child->GetParentWidget();

	while (Parent.IsValid())
	{
		if (!Parent->GetVisibility().IsVisible())
			return false;

		if (Parent->GetType() == SwitcherType)
		{
			TSharedPtr<SWidgetSwitcher> Switcher =
				StaticCastSharedPtr<SWidgetSwitcher>(Parent);

			if (Switcher->GetActiveWidget() != Child)
				return false;
		}

		Child = Parent;
		Parent = Parent->GetParentWidget();
	}

	return true;
}

EActiveTimerReturnType STutorialHighlight::Update(double InCurrentTime, float InDeltaTime)
{
	if (InCurrentTime - LastResolveTime > 0.25)
	{
		LastResolveTime = InCurrentTime;
		ResolveTargets();
	}
	Invalidate(EInvalidateWidgetReason::Paint);
	return EActiveTimerReturnType::Continue;
}

void STutorialHighlight::ResolveTargets()
{
	Targets.SetNum(TargetNames.Num());
	for (int32 i = 0; i < TargetNames.Num(); ++i)
	{
		if (IsWidgetOnScreen(Targets[i].Get())) continue;
		Targets[i] = UTutorialManager::FindWidgetByName(World.Get(), TargetNames[i]);
	}
}

int32 STutorialHighlight::OnPaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect,
	FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const
{
	const float Pulse = 0.5f + 0.5f * FMath::Sin(static_cast<float>(FSlateApplication::Get().GetCurrentTime()) * PulseSpeed);
	FLinearColor PaintColor = Color;
	PaintColor.A *= FMath::Lerp(0.35f, 1.f, Pulse);

	for (const TWeakObjectPtr<UWidget>& Target : Targets)
	{
		if (!IsWidgetOnScreen(Target.Get())) continue;

		const FGeometry& TargetGeometry = Target->GetCachedWidget()->GetPaintSpaceGeometry();
		const FVector2f TopLeft = FVector2f(AllottedGeometry.AbsoluteToLocal(TargetGeometry.GetAbsolutePosition())) - FVector2f(Padding);
		const FVector2f BottomRight = FVector2f(AllottedGeometry.AbsoluteToLocal(
			TargetGeometry.GetAbsolutePositionAtCoordinates(FVector2f(1.f, 1.f)))) + FVector2f(Padding);

		TArray<FVector2f> Points;
		Points.Add(TopLeft);
		Points.Add(FVector2f(BottomRight.X, TopLeft.Y));
		Points.Add(BottomRight);
		Points.Add(FVector2f(TopLeft.X, BottomRight.Y));
		Points.Add(TopLeft);

		FSlateDrawElement::MakeLines(OutDrawElements, LayerId, AllottedGeometry.ToPaintGeometry(), Points,
			ESlateDrawEffect::None, PaintColor, true, Thickness);
	}
	return LayerId + 1;
}
