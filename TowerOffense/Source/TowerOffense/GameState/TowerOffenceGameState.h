// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "TowerOffenceGameState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGameOverSignature, bool, bIsVictory);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEnemyCountChangedSignature, int32, Count);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnGameStartDelaySignature, float, Timestamp, float, Duration);

UENUM(BlueprintType)
enum class EGameResult : uint8
{
	None,
	Victory,
	Defeat
};


/**
 * 
 */
UCLASS()
class TOWEROFFENSE_API ATowerOffenceGameState : public AGameStateBase
{
	GENERATED_BODY()
	
public:
	ATowerOffenceGameState();
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	UFUNCTION(BlueprintCallable)
	float GetStartTimestamp() const { return MatchStartDelayTimestamp; }
	
	UFUNCTION(BlueprintCallable)
	void SetStartDelayTimestampAndDuration(const float Timestamp, const float Duration);
	
	UFUNCTION(BlueprintCallable)
	float GetStartDelayDuration() const { return MatchStartDelayDuration; }
		
	UFUNCTION(BlueprintCallable)
	void SetEnemyCount(int32 Value);
	
	UFUNCTION(BlueprintCallable)
	int32 GetEnemyCount() const { return EnemyCount; }
	
	UFUNCTION(BlueprintCallable)
	EGameResult GetGameResult() { return GameResult; }
	
	UFUNCTION(BlueprintCallable)
	void SetGameResult(EGameResult Value) { GameResult = Value; }
	
	UFUNCTION(BlueprintCallable)
	void SetPlayerAlivePawnCount(int32 Value);
	
	UFUNCTION(BlueprintCallable)
	int32 GetPlayerAlivePawnCount() const { return PlayerAlivePawnCount; }
		
	UFUNCTION(BlueprintCallable)
	int32 GetIsGameStartDelayStarted() const { return bIsGameStartDelayStarted; }
	
	UFUNCTION(BlueprintCallable)
	int32 GetIsGameStartDelayFinished() const { return bIsGameStartDelayFinished; }
	
	UFUNCTION(BlueprintCallable)
	void SetIsGameStartDelayStarted(bool Value);
	
	UFUNCTION(BlueprintCallable)
	void SetIsGameStartDelayFinished(bool Value);
	
	UFUNCTION()
	void OnRep_IsGameStartDelayStarted(bool OldValue);
	
	UFUNCTION()
	void OnRep_IsGameStartDelayFinished(bool OldValue);
	
	UFUNCTION()
	void OnRep_EnemyCount(int32 OldValue);
	
	UFUNCTION()
	void OnRep_GameResult(EGameResult OldValue);
	
	UPROPERTY(BlueprintAssignable)
	FOnGameOverSignature OnGameOver;
	
	UPROPERTY(BlueprintAssignable)
	FOnGameStartDelaySignature OnGameStartDelayStarted;
	
	UPROPERTY(BlueprintAssignable)
	FOnGameStartDelaySignature OnGameStartDelayFinished;
	
	UPROPERTY(BlueprintAssignable)
	FOnEnemyCountChangedSignature OnEnemyCountChanged;
	
	UPROPERTY(BlueprintReadOnly)
	TArray<FLinearColor> TeamColors {
		FLinearColor(1.0f, 0.395f, 0.0f),
		FLinearColor(1.0f, 0.0f, 0.51f),
		FLinearColor(0.0f, 0.358f, 1.0f),
		FLinearColor(0.053f, 1.0f, 0.0f),
	};
	
private:
	UPROPERTY(Replicated)
	float MatchStartDelayTimestamp = 0.0f;
	
	UPROPERTY(Replicated)
	float MatchStartDelayDuration = 0.0f;
	
	UPROPERTY(ReplicatedUsing = OnRep_EnemyCount)
	int32 EnemyCount = 0;
	
	UPROPERTY(ReplicatedUsing = OnRep_GameResult)
	EGameResult GameResult = EGameResult::None;
	
	UPROPERTY(Replicated)
	int32 PlayerAlivePawnCount = 0;
	
	UPROPERTY(ReplicatedUsing = OnRep_IsGameStartDelayStarted)
	bool bIsGameStartDelayStarted = false;
	
	UPROPERTY(ReplicatedUsing = OnRep_IsGameStartDelayFinished)
	bool bIsGameStartDelayFinished = false;
};
