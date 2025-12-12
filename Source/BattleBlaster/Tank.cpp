// Fill out your copyright notice in the Description page of Project Settings.


#include "Tank.h"
#include "Camera/CameraComponent.h"
#include "Kismet/GameplayStatics.h"
#include "BasePawn.h"




ATank::ATank()
{
	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	
	//Applying SpringArm and Camera Component to Tank
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring Arm"));
	SpringArm->SetupAttachment(CapsuleComp);

	//Attaching camera to spring arm 
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);

}

// Called when the game starts or when spawned
void ATank::BeginPlay()
{
	Super::BeginPlay();

	PlayerController = Cast<APlayerController>(Controller);
	if (PlayerController)
	{
		
		if (ULocalPlayer* LocalPlayer = PlayerController->GetLocalPlayer()) {
			
			
			if(UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer))
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}

	SetPlayerEnable(false);


}



// Called every frame
void ATank::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (PlayerController)
	{
		FHitResult HitResults;
		PlayerController->GetHitResultUnderCursor(ECC_Visibility, false, HitResults);
		HitResults.ImpactPoint;
		RotateTurret(HitResults.ImpactPoint);
		//DrawDebugSphere(GetWorld(), HitResults.ImpactPoint, 25.0f, 12, FColor::Red); // Drawing Sphere to show where cursor will be and where tank is aiming 
	}



}

// Called to bind functionality to input
void ATank::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent) ) 
	{

		EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ATank::MoveInput);

		EIC->BindAction(FireAction, ETriggerEvent::Started, this, &ATank::Fire);

		if (RotateAction) 
		{
			EIC->BindAction(RotateAction, ETriggerEvent::Triggered, this, &ATank::MoveRotation);
		}

	}

}


//after taking in input the tank will move funciton 
void ATank::MoveInput(const FInputActionValue& Value)
{
	float InputValue = Value.Get<float>();

	//UE_LOG(LogTemp, Display, TEXT("InputValue: %f"),InputValue);
	FVector DeltaLocation = FVector(0.0f, 0.0f, 0.0f);
	DeltaLocation.X = Speed * InputValue * UGameplayStatics::GetWorldDeltaSeconds(GetWorld());
	AddActorLocalOffset(DeltaLocation, true);

}

void ATank::MoveRotation(const FInputActionValue& Value)
{
	float InputValue = Value.Get<float>();
	FVector DeltaLocation = FVector(0.0f, 0.0f, 0.0f);
	// Calculate the amount of rotation to apply this frame
	float DeltaRotationYaw = RotationSpeed * InputValue * UGameplayStatics::GetWorldDeltaSeconds(GetWorld());

	// Create a Rotator with only the Yaw (Z-axis) rotation component
	FRotator DeltaRotation = FRotator(0.0f, DeltaRotationYaw, 0.0f);

	// Apply the rotation to the Actor relative to its current rotation
	AddActorLocalRotation(DeltaRotation, true);
}



void ATank::HandleDestruction()
{

	Super::HandleDestruction();

	//UE_LOG(LogTemp, Display, TEXT("Tank handle destruction"));
	
	SetActorHiddenInGame(true);
	SetActorTickEnabled(false);
	SetPlayerEnable(false);
	
	IsAlive = false;
	

}

void ATank::SetPlayerEnable(bool Enabled)
{
	if(PlayerController)
	{
		if(Enabled)
		{
			EnableInput(PlayerController);
		}
		else
		{
			DisableInput(PlayerController);
		}

		PlayerController->bShowMouseCursor = Enabled;
	}
}

