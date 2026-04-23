// Fill out your copyright notice in the Description page of Project Settings.


#include "TowerOffenceGameMode.h"

#include "TowerOffense/TowerOffencePlayerState.h"
#include "TowerOffense/GameState/TowerOffenceGameState.h"
#include "TowerOffense/HealthComponent/HealthComponent.h"
#include "TowerOffense/HUD/TowerOffenceHUD.h"
#include "TowerOffense/PlayerController/TowerOffencePlayerController.h"
#include "TowerOffense/TankPawn/TankPawn.h"
#include "TowerOffense/TowerPawn/TowerPawn.h"
#include "TowerOffense/TurretPawn/TurretPawn.h"


ATowerOffenceGameMode::ATowerOffenceGameMode()
{
	bUseSeamlessTravel = true;
	
	GameStateClass = ATowerOffenceGameState::StaticClass();
	PlayerControllerClass = ATowerOffencePlayerController::StaticClass();
	PlayerStateClass = ATowerOffencePlayerState::StaticClass();
	HUDClass = ATowerOffenceHUD::StaticClass();
}

void ATowerOffenceGameMode::RestartGame()
{
	if (TowerOffenceGS->GetGameResult() != EGameResult::None)
	{
		if (UWorld* World = GetWorld())
		{
			FString CurrentMapPath = World->GetCurrentLevel()->GetPathName();
			FString CleanPath = UWorld::RemovePIEPrefix(CurrentMapPath);
			FString PackageName = FPackageName::ObjectPathToPackageName(CleanPath);
			FString TravelURL = PackageName + TEXT("?listen");
			GetWorld()->ServerTravel(TravelURL);
		}
	}
}

void ATowerOffenceGameMode::OnTurretSpawn(const ATurretPawn* TurretPawn, UHealthComponent* HealthComp)
{
	if (!TurretPawn || !HealthComp) return;
	
	HealthComp->OnDeathStarted.AddUniqueDynamic(this, &ATowerOffenceGameMode::OnDeathEvent);
	
	// if enemy
	if (TurretPawn->IsA<ATowerPawn>())
	{
		TowerOffenceGS->SetEnemyCount(TowerOffenceGS->GetEnemyCount() + 1);
	}
	
	if (TurretPawn->IsA<ATankPawn>())
	{
		TowerOffenceGS->SetPlayerAlivePawnCount(TowerOffenceGS->GetPlayerAlivePawnCount() + 1);
	}
}

void ATowerOffenceGameMode::OnTurretDied(const UHealthComponent* HealthComp, const ATurretPawn* TurretPawn)
{
	if (bGameOver) return;
	
	if (TurretPawn->IsA<ATankPawn>())
	{
		TowerOffenceGS->SetPlayerAlivePawnCount(TowerOffenceGS->GetPlayerAlivePawnCount() - 1);
		if (TowerOffenceGS->GetPlayerAlivePawnCount() <= 0)
		{
			// lose
			bGameOver = true;
			if (TowerOffenceGS)
			{
				TowerOffenceGS->SetGameResult(EGameResult::Defeat);
				TowerOffenceGS->OnGameOver.Broadcast(false);
			}
		}		
	}
	else
	{
		// win
		if (TurretPawn->IsA<ATowerPawn>())
		{
			TowerOffenceGS->SetEnemyCount(TowerOffenceGS->GetEnemyCount() - 1);
			if (TowerOffenceGS->GetEnemyCount() <= 0)
			{
				bGameOver = true;
				if (TowerOffenceGS)
				{
					TowerOffenceGS->SetGameResult(EGameResult::Victory);
					TowerOffenceGS->OnGameOver.Broadcast(true);
				}		
			}
		}		
	}
}

void ATowerOffenceGameMode::BeginPlay()
{
	Super::BeginPlay();
	
	TowerOffenceGS = GetGameState<ATowerOffenceGameState>();
	
	TowerOffenceGS->SetStartDelayTimestampAndDuration(StartDelayDuration, GetWorld()->GetTimeSeconds());
}

void ATowerOffenceGameMode::PostLogin(APlayerController* NewPlayerController)
{
	Super::PostLogin(NewPlayerController);
	
	SetupDelayedGameStartTimer();
}

void ATowerOffenceGameMode::OnDeathEvent(const UHealthComponent* HealthComponent, AActor* ComponentOwner)
{
	ATurretPawn* TurretPawn = Cast<ATurretPawn>(ComponentOwner);
	OnTurretDied(HealthComponent, TurretPawn);
}

void ATowerOffenceGameMode::SetupDelayedGameStartTimer()
{
	FTimerHandle TimerHandle;
	GetWorldTimerManager().SetTimer(TimerHandle, this, &ATowerOffenceGameMode::NotifyOnGameStart, StartDelayDuration, false);
}

void ATowerOffenceGameMode::NotifyOnGameStart() const
{
	TowerOffenceGS->SetIsGameStartDelayFinished(true);
}
