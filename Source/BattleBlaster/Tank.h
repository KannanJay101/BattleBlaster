// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BasePawn.h"

#include "GameFramework/SpringArmComponent.h" //For spring arm functionality
//#include "Camera/CameraComponent.h" //For camera functionality

// // You can foward declare (optimzing performance) by putting this header within the tank.cpp or calling the class within this file 
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"


#include "InputAction.h"
#include "InputActionValue.h"
#include "EnhancedInputComponent.h"

// The generated header must be the last include!
#include "Tank.generated.h"

class UCameraComponent;

class UInputMappingcontext;



/**
 * 
 */
UCLASS()
class BATTLEBLASTER_API ATank : public ABasePawn
{
	GENERATED_BODY()

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:

	ATank();

	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	UPROPERTY(EditAnywhere, Category = "Input");
	UInputMappingContext* DefaultMappingContext; // Foward Declaring Class type 

	UPROPERTY(EditAnywhere, Category = "Input");
	UInputAction* MoveAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	class UInputAction* RotateAction; // Make sure to expose this to Blueprint/Editor

	UPROPERTY(EditAnywhere, Category = "Input")
	class UInputAction* FireAction; // Make sure to expose this to Blueprint/Editor

	UPROPERTY(VisibleAnywhere)
	USpringArmComponent* SpringArm;

	UPROPERTY(VisibleAnywhere)
	UCameraComponent* Camera;

	


	void MoveInput(const FInputActionValue& Value); //Moving Tank forward and backward
	void MoveRotation(const FInputActionValue& Value); // Rotating Tank left and right

	UPROPERTY(EditAnywhere);
	float Speed = 300.0f;

	UPROPERTY(EditAnywhere);
	float RotationSpeed = 50.0f;

	APlayerController* PlayerController;

	void HandleDestruction();
	void SetPlayerEnable(bool Enabled);

	bool IsAlive = true;
};
