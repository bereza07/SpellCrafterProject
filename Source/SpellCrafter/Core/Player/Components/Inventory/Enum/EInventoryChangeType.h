// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

/**
 * 
 */
UENUM(BlueprintType)
enum class EInventoryChangeType : uint8
{
	Added UMETA(DisplayName = "Added"),
	Removed UMETA(DisplayName = "Removed"),
	Updated UMETA(DisplayName = "Updated"),
};