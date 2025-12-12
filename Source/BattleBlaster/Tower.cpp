// Fill out your copyright notice in the Description page of Project Settings.


#include "Tower.h"

void ATower::BeginPlay()
{
	Super::BeginPlay(); //Making sure to call the parent class's BeginPlay function

	FTimerHandle FireTimerHandle;
	GetWorldTimerManager().SetTimer(FireTimerHandle, this, &ATower::CheckFireCondtion, FireRate, true);

	

	

}

void ATower::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime); //Mkaing sure to call the parent class's Tick function
	/*if(Tank)
	{
		Range = FVector::Dist(GetActorLocation(), Tank->GetActorLocation());
		if (Range <= FireRange) 
		{
			RotateTurret(Tank->GetActorLocation());
		}
	}*/

	if (IsinFireRange()) {

		RotateTurret(Tank->GetActorLocation());
		
	}


}

void ATower::CheckFireCondtion()
{
	/*if (Tank) {
		float DistanceToTank = FVector::Dist(GetActorLocation(), Tank->GetActorLocation());
		if (DistanceToTank <= FireRange) {
			Fire();
		}
	}*/



	if (Tank && Tank->IsAlive && IsinFireRange()) 
	{
		Fire();
	}
	
}

bool ATower::IsinFireRange()
{
	bool Results = false; 
	if (Tank) {
		float DistanceToTank = FVector::Dist(GetActorLocation(), Tank->GetActorLocation());
		Results = (DistanceToTank <= FireRange);
	}
	return Results;
}


void ATower::HandleDestruction()
{
	Super::HandleDestruction();
	
	Destroy();
}