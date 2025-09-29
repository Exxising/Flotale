// Fill out your copyright notice in the Description page of Project Settings.
#include "Flotale/Character/PlayerCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values
APlayerCharacter::APlayerCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	springArm	= CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring Arm Component"));
	camera		= CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	
	GetMesh()->SetRelativeLocationAndRotation(FVector(0.0f, 0.0f, -90.0f), FQuat(FRotator(0.0f, -90.0f, 0.0f)));

	springArm->SetupAttachment(GetMesh());
	camera->SetupAttachment(springArm, USpringArmComponent::SocketName);

	springArm->bUsePawnControlRotation								= true;

	GetCharacterMovement()->bOrientRotationToMovement		= true;
	GetCharacterMovement()->bUseControllerDesiredRotation		= true;
	GetCharacterMovement()->bIgnoreBaseRotation					= true;
}

// Called when the game starts or when spawned
void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	APlayerController* controller = Cast<APlayerController>(Controller);
	if (controller != nullptr)
	{
		UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(controller->GetLocalPlayer());
		if (Subsystem != nullptr)
		{
			Subsystem->AddMappingContext(defaultMappingContext, 0);
		}
	}
}

// Called every frame
void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	UEnhancedInputComponent* input = Cast<UEnhancedInputComponent>(PlayerInputComponent);

	if (input != nullptr)
	{
		input->BindAction(moveAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Move);
	}
}

void APlayerCharacter::Move(const FInputActionInstance& Instance)
{
	FVector2D movementVector = Instance.GetValue().Get<FVector2D>();
	if (Controller != nullptr)
	{
		const FRotator rotation = Controller->GetControlRotation();
		const FRotator yawRotation(0, rotation.Yaw, 0);
		const FVector forwardDir = FRotationMatrix(yawRotation).GetUnitAxis(EAxis::X);
		const FVector rightDir = FRotationMatrix(yawRotation).GetUnitAxis(EAxis::Y);

		AddMovementInput(forwardDir, movementVector.Y);
		AddMovementInput(rightDir, movementVector.X);
	}
}
