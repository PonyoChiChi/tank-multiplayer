// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "TowerOffencePlayerController.generated.h"

class UHealthComponent;


/**
 * 
 */
UCLASS()
class TOWEROFFENSE_API ATowerOffencePlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	ATowerOffencePlayerController();
	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	UFUNCTION(Server, Reliable, BlueprintCallable)
	void Server_RestartGame();
	
	UFUNCTION(BlueprintCallable)
	void SetPlayerEnabledState(bool bEnabled);
		
	UFUNCTION(Exec)
	void Cheat(const FString& Command);
	
	UFUNCTION(Server, Reliable)
	void Server_Cheat(const FString& Command);
	
	UFUNCTION(BlueprintCallable)
	FORCEINLINE bool GetIsPlayerEnabledState() const { return bIsPlayerEnabled; }
	
	UFUNCTION()
	void OnGameStartDelayFinished(const float Timestamp, const float Duration);
	
protected:
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;
	
	UFUNCTION()
	void OnGameOverEvent(bool bIsVictory);
	
	UFUNCTION()
	void OnDeathEvent(const UHealthComponent* HealthComponent, AActor* ComponentOwner);
	
	UFUNCTION()
	void OnRep_IsPlayerEnabled(bool bOldValue);
		
	UFUNCTION(BlueprintNativeEvent)
	void DisablePlayer();
	
	UFUNCTION(BlueprintImplementableEvent)
	void EnablePlayer();
	
	UFUNCTION(BlueprintImplementableEvent)
	void HandleGameOver(bool bIsVictory);
	
private:	
	UPROPERTY(ReplicatedUsing = OnRep_IsPlayerEnabled)
	bool bIsPlayerEnabled = true;
};
