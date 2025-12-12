// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"


#include "Components/CapsuleComponent.h"
#include "Projectile.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"


#include "BasePawn.generated.h"

UCLASS()
class BATTLEBLASTER_API ABasePawn : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ABasePawn();

	UPROPERTY(VisibleAnywhere);
	UCapsuleComponent* CapsuleComp; 


	//These two meshes are together Base is for the car component and turret for the shooting component
	//Base Mesh for Tank
	UPROPERTY(VisibleAnywhere);
	UStaticMeshComponent* BaseMesh;


	//Turret Mesh for Tank
	UPROPERTY(VisibleAnywhere);
	UStaticMeshComponent* TurretMesh;

	UPROPERTY(VisibleAnywhere);
	USceneComponent* ProjectileSpawnPoint;

	UPROPERTY(EditAnywhere);
	TSubclassOf<AProjectile> ProjectileClass;

	void RotateTurret(FVector LookAtTarget);

	UPROPERTY(EditAnywhere)
	UNiagaraSystem* DeathParticle;

	UPROPERTY(EditAnywhere)
	USoundBase* DeathSound;

	void Fire();

	void HandleDestruction();
};
