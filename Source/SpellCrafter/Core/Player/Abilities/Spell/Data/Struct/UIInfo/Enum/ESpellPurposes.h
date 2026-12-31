#pragma once


UENUM(Blueprintable)
enum class ESpellPurposes : uint8
{
	Damage UMETA(DisplayName = "Damage"),
	Pressure UMETA(DisplayName = "Pressure"),
};
