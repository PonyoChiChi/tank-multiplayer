// Fill out your copyright notice in the Description page of Project Settings.


#include "TowerOffenceGameState.h"

#include "Net/UnrealNetwork.h"


ATowerOffenceGameState::ATowerOffenceGameState()
{
	bReplicates = true;
}

void ATowerOffenceGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(ATowerOffenceGameState, MatchStartDelayTimestamp);
	DOREPLIFETIME(ATowerOffenceGameState, MatchStartDelayDuration);
	DOREPLIFETIME(ATowerOffenceGameState, EnemyCount);
	DOREPLIFETIME(ATowerOffenceGameState, bIsGameStartDelayStarted);
	DOREPLIFETIME(ATowerOffenceGameState, bIsGameStartDelayFinished);
}

void ATowerOffenceGameState::SetStartDelayTimestampAndDuration(const float Timestamp, const float Duration)
{
	MatchStartDelayTimestamp = Timestamp;
	MatchStartDelayDuration = Duration;
	SetIsGameStartDelayStarted(true);
}

void ATowerOffenceGameState::SetEnemyCount(int Value)
{
	EnemyCount = Value;
	OnEnemyCountChanged.Broadcast(EnemyCount);
}

void ATowerOffenceGameState::SetPlayerAlivePawnCount(int32 Value)
{
	PlayerAlivePawnCount = Value;
}

void ATowerOffenceGameState::SetIsGameStartDelayStarted(bool Value)
{
	bool bOldValue = bIsGameStartDelayStarted;
	bIsGameStartDelayStarted = Value;
	OnRep_IsGameStartDelayStarted(bOldValue);
}

void ATowerOffenceGameState::OnRep_IsGameStartDelayStarted(bool OldValue)
{
	if (bIsGameStartDelayStarted)
	{
		OnGameStartDelayStarted.Broadcast(MatchStartDelayTimestamp, MatchStartDelayDuration);
	}
}

void ATowerOffenceGameState::OnRep_IsGameStartDelayFinished(bool OldValue)
{
	if (bIsGameStartDelayFinished)
	{
		OnGameStartDelayFinished.Broadcast(MatchStartDelayTimestamp, MatchStartDelayDuration);
	}
}

void ATowerOffenceGameState::OnRep_EnemyCount(int32 OldValue)
{
	OnEnemyCountChanged.Broadcast(EnemyCount);
}

void ATowerOffenceGameState::OnRep_GameResult(EGameResult OldValue)
{
	if (GameResult == EGameResult::None) return;
	OnGameOver.Broadcast(GameResult == EGameResult::Victory);
}

void ATowerOffenceGameState::SetIsGameStartDelayFinished(bool Value)
{
	bool bOldValue = bIsGameStartDelayFinished;
	bIsGameStartDelayFinished = Value;
	OnRep_IsGameStartDelayFinished(bOldValue);
}
