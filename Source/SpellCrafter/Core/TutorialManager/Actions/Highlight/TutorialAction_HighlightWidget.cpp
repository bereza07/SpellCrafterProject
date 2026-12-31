// Fill out your copyright notice in the Description page of Project Settings.


#include "TutorialAction_HighlightWidget.h"

#include "SpellCrafter/Core/TutorialManager/TutorialManager.h"

void UTutorialAction_HighlightWidget::Execute_Implementation(UTutorialManager* TutorialMan)
{
	if (!TutorialMan) return;
	TutorialMan->HighlightWidgets(WidgetNames);
}
