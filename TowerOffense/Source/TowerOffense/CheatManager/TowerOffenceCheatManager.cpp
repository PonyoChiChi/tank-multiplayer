// Fill out your copyright notice in the Description page of Project Settings.


#include "TowerOffenceCheatManager.h"

#include "TowerOffense/TowerOffencePlayerState.h"
#include "TowerOffense/GameState/TowerOffenceGameState.h"
#include "TowerOffense/PlayerController/TowerOffencePlayerController.h"


void UTowerOffenceCheatManager::SetTeam(int32 Id)
{
	if (Id < 0 || Id >= GetWorld()->GetGameState<ATowerOffenceGameState>()->TeamColors.Num())
	{
		UE_LOG(LogTemp, Warning, TEXT("SetTeam failed! Wrong Id!"));
	}
	
	if (ATowerOffencePlayerState* PS = GetPlayerController()->GetPlayerState<ATowerOffencePlayerState>())
	{
		PS->Server_SetTeamId(Id);
		UE_LOG(LogTemp, Warning, TEXT("Team changed to %d"), Id);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("SetTeam failed!"));
	}
}
