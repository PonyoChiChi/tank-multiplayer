// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "TowerOffenceHUD.generated.h"

/**
 * 
 */
UCLASS()
class TOWEROFFENSE_API ATowerOffenceHUD : public AHUD
{
	GENERATED_BODY()
	
public:	
	UFUNCTION(BlueprintImplementableEvent)
	void SetupWidgets();
	
	UFUNCTION(BlueprintImplementableEvent)
	void ShowResultGameWidget(bool bIsVictory);
	
	UFUNCTION(BlueprintImplementableEvent)
	void ShowGameStartWidget(const float TimeUntilStart);
	
protected:
	virtual void BeginPlay() override;
	
	UFUNCTION()
	void GameStartDelayStarted(const float Timestamp, const float Duration);
		
	UFUNCTION()
	void OnGameOverEvent(bool bIsVictory);
};
