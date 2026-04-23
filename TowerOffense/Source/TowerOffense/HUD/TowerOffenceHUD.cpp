// Fill out your copyright notice in the Description page of Project Settings.


#include "TowerOffenceHUD.h"

#include "TowerOffense/GameState/TowerOffenceGameState.h"


void ATowerOffenceHUD::BeginPlay()
{
	Super::BeginPlay();
	
	SetupWidgets();
	
	if (ATowerOffenceGameState* GS = GetWorld()->GetGameState<ATowerOffenceGameState>())
	{
		GS->OnGameOver.AddUniqueDynamic(this, &ATowerOffenceHUD::OnGameOverEvent);
		
		if (GS->GetIsGameStartDelayStarted())
		{
			GameStartDelayStarted(GS->GetStartTimestamp(), GS->GetStartDelayDuration());
		}
		else
		{
			GS->OnGameStartDelayStarted.AddUniqueDynamic(this, &ATowerOffenceHUD::GameStartDelayStarted);
		}
	}
}

void ATowerOffenceHUD::GameStartDelayStarted(const float Timestamp, const float Duration)
{
	UE_LOG(LogTemp, Error, TEXT("Timestamp = %f | Duration = %f | GetTimeSeconds = %f"), Timestamp, Duration, GetWorld()->GetTimeSeconds());
	
	float TimeUntilStart = Timestamp + Duration - GetWorld()->GetTimeSeconds();
	ShowGameStartWidget(TimeUntilStart);
}

void ATowerOffenceHUD::OnGameOverEvent(bool bIsVictory)
{
	ShowResultGameWidget(bIsVictory);
}
