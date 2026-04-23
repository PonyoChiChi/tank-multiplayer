// Fill out your copyright notice in the Description page of Project Settings.


#include "TowerOffencePlayerController.h"

#include "Net/UnrealNetwork.h"
#include "TowerOffense/CheatManager/TowerOffenceCheatManager.h"
#include "TowerOffense/GameMode/TowerOffenceGameMode.h"
#include "TowerOffense/GameState/TowerOffenceGameState.h"
#include "TowerOffense/HealthComponent/HealthComponent.h"
#include "TowerOffense/TurretPawn/TurretPawn.h"


ATowerOffencePlayerController::ATowerOffencePlayerController()
{
	CheatClass = UTowerOffenceCheatManager::StaticClass();
	
	bReplicates = true;
}

void ATowerOffencePlayerController::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(ATowerOffencePlayerController, bIsPlayerEnabled);
}

void ATowerOffencePlayerController::Server_RestartGame_Implementation()
{
	if (UWorld* World = GetWorld())
	{
		if (ATowerOffenceGameMode* GM = World->GetAuthGameMode<ATowerOffenceGameMode>())
		{
			GM->RestartGame();
		}		
	}	
}

void ATowerOffencePlayerController::SetPlayerEnabledState(bool bEnabled)
{
	bool OldValue = bIsPlayerEnabled;
	bIsPlayerEnabled = bEnabled;
	OnRep_IsPlayerEnabled(OldValue);
}

void ATowerOffencePlayerController::BeginPlay()
{
	Super::BeginPlay();
		
	if (HasAuthority())
	{
		SetPlayerEnabledState(false);
	}
	
	if (ATowerOffenceGameState* GS = GetWorld()->GetGameState<ATowerOffenceGameState>())
	{
		GS->OnGameOver.AddUniqueDynamic(this, &ATowerOffencePlayerController::OnGameOverEvent);
		GS->OnGameStartDelayFinished.AddUniqueDynamic(this, &ATowerOffencePlayerController::OnGameStartDelayFinished);
		
		if (GS->GetIsGameStartDelayFinished() && HasAuthority())
		{
			SetPlayerEnabledState(true);
		}
	}
}

void ATowerOffencePlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	
	if (ATurretPawn* TurretPawn = Cast<ATurretPawn>(InPawn))
	{
		if (UHealthComponent* HealthComp = TurretPawn->FindComponentByClass<UHealthComponent>())
		{
			HealthComp->OnDeathStarted.AddUniqueDynamic(this, &ATowerOffencePlayerController::OnDeathEvent);
		}
	}
}

void ATowerOffencePlayerController::OnUnPossess()
{
	if (ATurretPawn* TurretPawn = Cast<ATurretPawn>(GetPawn()))
	{
		if (UHealthComponent* HealthComponent = TurretPawn->FindComponentByClass<UHealthComponent>())
		{
			HealthComponent->OnDeathStarted.RemoveAll(this);
		}
	}
	
	Super::OnUnPossess();
}

void ATowerOffencePlayerController::OnGameOverEvent(bool bIsVictory)
{
	HandleGameOver(bIsVictory);
}

void ATowerOffencePlayerController::Cheat(const FString& Command)
{
	Server_Cheat(Command);
}

void ATowerOffencePlayerController::Server_Cheat_Implementation(const FString& Command)
{
	if (CheatManager)
	{
		CheatManager->ProcessConsoleExec(*Command, *GLog, this);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Server | CheatManager is null!"));
	}
}

void ATowerOffencePlayerController::OnGameStartDelayFinished(const float Timestamp, const float Duration)
{
	if (HasAuthority())
	{
		SetPlayerEnabledState(true);
	}
}

void ATowerOffencePlayerController::OnDeathEvent(const UHealthComponent* HealthComponent, AActor* ComponentOwner)
{
	if (GetPawn() == Cast<APawn>(ComponentOwner))
	{
		if (HasAuthority())
		{
			SetPlayerEnabledState(false);
		}
	}	
}

void ATowerOffencePlayerController::OnRep_IsPlayerEnabled(bool bOldValue)
{
	if (bIsPlayerEnabled)
	{
		EnablePlayer();
	}
	else
	{
		DisablePlayer();
	}
}

void ATowerOffencePlayerController::DisablePlayer_Implementation()
{
	FInputModeGameAndUI InputMode;
    InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
    InputMode.SetHideCursorDuringCapture(false);
	SetInputMode(InputMode);
}


