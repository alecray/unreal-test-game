// Copyright Epic Games, Inc. All Rights Reserved.

#include "TestCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

ATestCharacter::ATestCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	// The controller rotates the camera, not the body. The body instead turns to
	// face whatever direction it is moving (set up on the movement component below).
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	UCharacterMovementComponent* Move = GetCharacterMovement();
	Move->bOrientRotationToMovement = true;             // turn body toward movement direction
	Move->RotationRate = FRotator(0.0f, 500.0f, 0.0f);  // how fast it turns
	Move->JumpZVelocity = 500.0f;
	Move->AirControl = 0.35f;
	Move->MaxWalkSpeed = 500.0f;

	// --- Placeholder cube body ---
	// The capsule (created by ACharacter) is the collision + root. The cube is a
	// purely visual child. The engine's basic cube is 100x100x100 uu; the capsule is
	// ~176 uu tall (88 half-height) and ~68 wide, so scale the cube to roughly fill it.
	CubeMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CubeMesh"));
	CubeMesh->SetupAttachment(GetCapsuleComponent());
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeAsset.Succeeded())
	{
		CubeMesh->SetStaticMesh(CubeAsset.Object);
	}
	CubeMesh->SetRelativeScale3D(FVector(0.7f, 0.7f, 1.75f));
	CubeMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 0.0f));
	CubeMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision); // the capsule already handles collision

	// --- Third-person camera ---
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;          // distance behind the character
	CameraBoom->bUsePawnControlRotation = true;    // boom follows the controller (mouse) rotation
	CameraBoom->SocketOffset = FVector(0.0f, 0.0f, 50.0f);

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false; // the boom drives rotation, not the camera itself
}

void ATestCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// Axis/action names below are defined in Config/DefaultInput.ini.
	PlayerInputComponent->BindAxis("MoveForward", this, &ATestCharacter::MoveForward);
	PlayerInputComponent->BindAxis("MoveRight", this, &ATestCharacter::MoveRight);
	PlayerInputComponent->BindAxis("Turn", this, &ATestCharacter::Turn);
	PlayerInputComponent->BindAxis("LookUp", this, &ATestCharacter::LookUp);

	PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ACharacter::Jump);
	PlayerInputComponent->BindAction("Jump", IE_Released, this, &ACharacter::StopJumping);
}

void ATestCharacter::MoveForward(float Value)
{
	if (Controller && Value != 0.0f)
	{
		// Move along the camera's forward direction (ignoring pitch).
		const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		AddMovementInput(Direction, Value);
	}
}

void ATestCharacter::MoveRight(float Value)
{
	if (Controller && Value != 0.0f)
	{
		const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		AddMovementInput(Direction, Value);
	}
}

void ATestCharacter::Turn(float Value)
{
	AddControllerYawInput(Value);
}

void ATestCharacter::LookUp(float Value)
{
	AddControllerPitchInput(Value);
}
