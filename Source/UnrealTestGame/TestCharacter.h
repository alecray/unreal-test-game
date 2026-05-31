// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "TestCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UStaticMeshComponent;

/**
 *  A simple third-person character that uses a cube as a placeholder body.
 *  Camera orbits behind the cube on a spring arm; movement is relative to the camera.
 *  Later this cube mesh can be swapped for a skeletal mesh imported from Blender.
 */
UCLASS()
class UNREALTESTGAME_API ATestCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ATestCharacter();

protected:
	/** Binds the classic axis/action mappings (defined in Config/DefaultInput.ini). */
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	/** Spring arm that holds the camera a fixed distance behind the character. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	/** The third-person follow camera. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;

	/** Placeholder cube body. Swap this mesh for a Blender import later. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mesh", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* CubeMesh;

	// --- Input handlers ---
	void MoveForward(float Value);
	void MoveRight(float Value);
	void Turn(float Value);
	void LookUp(float Value);
};
