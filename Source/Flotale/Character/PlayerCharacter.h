// Fill out your copyright notice in the Description page of Project Settings.
#pragma once

#include "CoreMinimal.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"

#include "GameFramework/Character.h"
#include "PlayerCharacter.generated.h"


UCLASS()
class FLOTALE_API APlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	APlayerCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	TObjectPtr<class USpringArmComponent> springArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	TObjectPtr<class UCameraComponent> camera;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<class UInputMappingContext> defaultMappingContext;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<class UInputAction> moveAction;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<class UInputAction> interactAction;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<class UInputAction> inventoryAction;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<class UInputAction> slot1Action;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<class UInputAction> slot2Action;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<class UInputAction> slot3Action;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<class UInputAction> slot4Action;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<class UInputAction> slot5Action;

protected:
	void Move(const  FInputActionInstance& instance);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
