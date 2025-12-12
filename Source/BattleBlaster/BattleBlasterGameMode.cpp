// Fill out your copyright notice in the Description page of Project Settings.

// Include the header for this GameMode class
#include "BattleBlasterGameMode.h" 
// Include the header for the ATower class, so we know what it is
#include "Tower.h" 
// Include the GameplayStatics library, which has many useful functions like GetAllActorsOfClass
#include "Kismet/GameplayStatics.h" 
// Include the Tank header, so we can cast to it (Assumed header name)
#include "Tank.h" 
#include "BattleBlasterGameInstance.h"

// This function is called automatically when the game starts, after actors are placed
void ABattleBlasterGameMode::BeginPlay()
{
    // Always call the parent class's version of the function first!
    Super::BeginPlay();

    // --- 1. FIND ALL TOWERS ---

    // Create a TArray (Unreal's dynamic array) to store pointers to AActor objects
    TArray<AActor*> Towers;
    // Use a static helper function to find ALL actors of the ATower class in the world
    // and store them in our 'Towers' array.
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), ATower::StaticClass(), Towers);

    // Get the total number of items in the 'Towers' array and store it.
    // 'TowerCount' is likely a member variable defined in your .h file (e.g., int32 TowerCount;)
    TowerCount = Towers.Num();

    // Print a debug message to the log showing how many towers we found.
    UE_LOG(LogTemp, Display, TEXT("Number of towers: %d"), TowerCount);

    // --- 2. FIND THE PLAYER'S TANK ---

    // Get the pawn (the actor controlled by the player) for player 0.
    APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);

    // Check if PlayerPawn is valid (not null). If it's null, the game might not have a player.
    if (PlayerPawn)
    {
        // Try to cast the general APawn* to the specific ATank*
        // 'Tank' is also likely a member variable in your .h file (e.g., ATank* Tank;)
        Tank = Cast<ATank>(PlayerPawn);

        // Check if the cast FAILED (if Tank is nullptr)
        if (!Tank)
        {
            // Log an error if the player's pawn wasn't an ATank.
            UE_LOG(LogTemp, Display, TEXT("GameMode: Failed to find the tank actor!"));
        }
    }

    // --- 3. GIVE EVERY TOWER A REFERENCE TO THE TANK ---

    // Initialize a counter for our loop
    int32 LoopIndex = 0;

    // Loop through all the towers we found, one by one
    while (LoopIndex < TowerCount)
    {
        // Get the AActor* from the 'Towers' array at the current loop index
        AActor* TowerActor = Towers[LoopIndex];

        // Safety check: Is the actor pointer valid?
        if (TowerActor)
        {
            // Since we got it from an TArray<AActor*>, we must cast it back to ATower*
            // to access ATower-specific variables and functions.
            ATower* Tower = Cast<ATower>(TowerActor);

            // CRITICAL CHECK:
            // 1. Did we successfully cast to ATower? (Is 'Tower' valid?)
            // 2. Did we successfully find and cast the player's Tank? (Is 'Tank' valid?)
            if (Tower && Tank)
            {
                // *** THIS IS THE MAIN GOAL OF THE SCRIPT ***
                // Set the 'Tank' variable (which must exist in Tower.h) inside this
                // specific Tower object to point to the player's Tank.
                Tower->Tank = Tank; // Now this tower "knows" where the player is.

                // Log a success message, printing the name of the tower for confirmation
                UE_LOG(LogTemp, Display, TEXT("%s setting the tank variable"), *Tower->GetActorNameOrLabel());
            }
            else
            {
                // Log a failure if the cast to ATower failed (or if the Tank is missing)
                UE_LOG(LogTemp, Display, TEXT("GameMode: Failed to cast to Tower at index %d"), LoopIndex);
                
            }
        }
        else
        {
            // Log a failure if the actor in the array was null for some reason
            UE_LOG(LogTemp, Display, TEXT("GameMode: Tower actor is null at index %d"), LoopIndex);
        }

        // Increment the loop counter to move to the next tower
        LoopIndex++;
    }

    APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);

    if (PlayerController) 
    {
       ScreenMessageWidget =  CreateWidget<UScreenMessage>(PlayerController, ScreenMessageClass);
       if (ScreenMessageWidget)
       {
           ScreenMessageWidget->AddToPlayerScreen();
           ScreenMessageWidget->SetMessageText("Get Ready!");
       }
    } 

    

    CountDownSeconds = CountDownDelay;
    GetWorldTimerManager().SetTimer(CountdownTimerHandle, this, &ABattleBlasterGameMode::OnGameOverTimerTimeout, 1.0f, true);
}


void ABattleBlasterGameMode::OnGameOverTimerTimeout()
{
    CountDownSeconds -= 1;
    
    if (CountDownSeconds > 0) 
    {

   
        //UE_LOG(LogTemp, Display, TEXT("Countdown: %d"), CountDownSeconds);
        ScreenMessageWidget->SetMessageText(FString::FromInt(CountDownSeconds));
        Tank->SetPlayerEnable(false);

    }else if (CountDownSeconds == 0)
    {
        ScreenMessageWidget->SetMessageText("GO!");
        Tank->SetPlayerEnable(true);
    }else
    {
        GetWorldTimerManager().ClearTimer(CountdownTimerHandle);
        UE_LOG(LogTemp, Display, TEXT("Clear Timer"));
        ScreenMessageWidget->SetVisibility(ESlateVisibility::Hidden);
    }
}

void ABattleBlasterGameMode::ActorDied(AActor* DeadActor)
{
    bool IsGameOver = false;
   




    if (DeadActor == Tank)
    {
        ///Tank has died 
        
        Tank->HandleDestruction();
        IsGameOver = true;
        
  
    }else
    {
        //Tower Died 
        ATower* DeadTower = Cast<ATower>(DeadActor);
        if(DeadTower)
        {
            
            //UE_LOG(LogTemp, Display, TEXT("Tower Died!"));
            DeadTower->HandleDestruction();
            TowerCount--; 

            if (TowerCount == 0 )
            {
                UE_LOG(LogTemp, Display, TEXT("All Towers are dead!"))
                IsGameOver = true;
                IsVictory = true;
            }
        }

    }

    if (IsGameOver) 
    {
        FString GameOverString = IsVictory ? "Victory!" : "Defeat!";

        //UE_LOG(LogTemp, Display, TEXT("Game is Over: %s"), *GameOverString);
        ScreenMessageWidget->SetMessageText(GameOverString);
        ScreenMessageWidget->SetVisibility(ESlateVisibility::Visible);


        FTimerHandle GameOverTimerHandle;
        GetWorldTimerManager().SetTimer(GameOverTimerHandle, this, &ABattleBlasterGameMode::OnGameOverTimerTimeOut, GameOverDelay, false);

 
 
    }
}

void ABattleBlasterGameMode::OnGameOverTimerTimeOut()
{

    UGameInstance* GameInstance = GetGameInstance();
    if(GameInstance)
    {
        UBattleBlasterGameInstance* BattleBlasterGameInstance = Cast<UBattleBlasterGameInstance>(GameInstance);
           if(BattleBlasterGameInstance)
           {
               if (IsVictory)
               {
                   BattleBlasterGameInstance->LoadNextLevel();
                   UE_LOG(LogTemp, Display, TEXT("Next Level"));
               }
               else
               {
                   BattleBlasterGameInstance->RestartCurrentLevel();
                   UE_LOG(LogTemp, Display, TEXT("Restarting Level"));
               }

           }
    }
   
}

