// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TestGameMode.generated.h"

/**
 *  Game mode that makes the cube character the default pawn the player possesses.
 */
UCLASS()
class UNREALTESTGAME_API ATestGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ATestGameMode();
};
