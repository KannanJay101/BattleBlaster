// Fill out your copyright notice in the Description page of Project Settings.


#include "BasePawn.h"

// Sets default values
ABasePawn::ABasePawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule Component"));
	SetRootComponent(CapsuleComp);

	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Base Mesh"));
	BaseMesh->SetupAttachment(CapsuleComp);

	TurretMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Turret Mesh"));
	TurretMesh->SetupAttachment(BaseMesh);

	ProjectileSpawnPoint = CreateDefaultSubobject<USceneComponent>(TEXT("ProjectileSpawnPoint"));
	ProjectileSpawnPoint->SetupAttachment(TurretMesh);


}

void ABasePawn::RotateTurret(FVector LookAtTarget)
{

	//Vector distance between 
	FVector VectorToTarget = LookAtTarget - TurretMesh->GetComponentLocation();
	VectorToTarget.Rotation().Yaw;


	FRotator LookAtRotation = FRotator(0.0f, VectorToTarget.Rotation().Yaw, 0.0f);

	FRotator InterpolatedRotation = FMath::RInterpTo(TurretMesh->GetComponentRotation(), LookAtRotation, GetWorld()->GetDeltaSeconds(), 10.0f);
	TurretMesh->SetWorldRotation(InterpolatedRotation);
}

void ABasePawn::Fire()
{
	FVector SpawnLocation = ProjectileSpawnPoint->GetComponentLocation();
	FRotator SpawnRotation = ProjectileSpawnPoint->GetComponentRotation();

	//DrawDebugSphere(GetWorld(), SpawnLocation, 25.0f, 12, FColor::Red, false, 3.0f);

	AProjectile* Projectile = GetWorld()->SpawnActor<AProjectile>(ProjectileClass,SpawnLocation,SpawnRotation);
	if(Projectile)
	{
		Projectile->SetOwner(this);
		AActor* ProjectileOwner = Projectile->GetOwner();

		if (ProjectileOwner) 
		{
			ProjectileOwner->GetActorNameOrLabel();
			UE_LOG(LogTemp, Display, TEXT("Projectile owner: %s"), *ProjectileOwner->GetActorLabel());
		}
	}

}

void ABasePawn::HandleDestruction()
{

	UE_LOG(LogTemp, Display, TEXT("BasePawn handle destruction"));
	if (DeathParticle) 
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, DeathParticle, GetActorLocation(), GetActorRotation()); //Spawning explosion particle after death
	}

	if (DeathSound)
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), DeathSound, GetActorLocation()); // Using gameplaystatics:: calling playsound function at actor(BasePawn) location 
	}
}

