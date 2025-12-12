// Fill out your copyright notice in the Description page of Project Settings.


#include "BattleBlasterGameInstance.h"

#include "Kismet/GameplayStatics.h"

void UBattleBlasterGameInstance::ChangeLevel(int32 Index)
{
	if (Index > 0  && Index <= LastLevelIndex)
	{
		CurrrentLevelIndex = Index;

		FString LevelNameString = FString::Printf(TEXT("Level_%d"), CurrrentLevelIndex);
		UGameplayStatics::OpenLevel(GetWorld(), *LevelNameString);
		
	}
}


void UBattleBlasterGameInstance:: LoadNextLevel()
{
	if (CurrrentLevelIndex < LastLevelIndex) {
		ChangeLevel(CurrrentLevelIndex + 1);
	}
	else {
		RestartGame();
	}
};


void UBattleBlasterGameInstance::RestartCurrentLevel()
{
	ChangeLevel(CurrrentLevelIndex);
};

void UBattleBlasterGameInstance::RestartGame()
{

	ChangeLevel(1);
};