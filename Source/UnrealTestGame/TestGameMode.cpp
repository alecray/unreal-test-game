// Copyright Epic Games, Inc. All Rights Reserved.

#include "TestGameMode.h"
#include "TestCharacter.h"

ATestGameMode::ATestGameMode()
{
	// Possess the cube character when play begins. The level's PlayerStart decides
	// where it spawns.
	DefaultPawnClass = ATestCharacter::StaticClass();
}
