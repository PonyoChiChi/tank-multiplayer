// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TowerOffenceGameMode.generated.h"

class ATowerOffenceGameState;
class ATurretPawn;
class UHealthComponent;


/**
 * 
 */
UCLASS()
class TOWEROFFENSE_API ATowerOffenceGameMode : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	ATowerOffenceGameMode();
	
	UFUNCTION(BlueprintCallable)
	void RestartGame();
	
	UFUNCTION(BlueprintCallable)
	void OnTurretSpawn(const ATurretPawn* TurretPawn, UHealthComponent* HealthComp);
	
	UFUNCTION(BlueprintCallable)
	void OnTurretDied(const UHealthComponent* HealthComponent, const ATurretPawn* TurretPawn);
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	float StartDelayDuration = 3.0f;
	
protected:
	virtual void BeginPlay() override;
	virtual void PostLogin(APlayerController* NewPlayerController) override;
	
	UFUNCTION()
	void OnDeathEvent(const UHealthComponent* HealthComponent, AActor* ComponentOwner);
		
	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<ATowerOffenceGameState> TowerOffenceGS = nullptr;
	
private:
	void SetupDelayedGameStartTimer();
	void NotifyOnGameStart() const;
	bool bGameOver = false;
};
