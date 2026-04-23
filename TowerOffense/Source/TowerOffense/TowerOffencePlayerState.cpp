// Fill out your copyright notice in the Description page of Project Settings.


#include "TowerOffencePlayerState.h"

#include "Net/UnrealNetwork.h"

void ATowerOffencePlayerState::Server_SetTeamId_Implementation(int32 Id)
{
	SetTeamId(Id);	
	OnRep_TeamId();
}

void ATowerOffencePlayerState::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(ATowerOffencePlayerState, TeamId);
}

void ATowerOffencePlayerState::OnRep_TeamId()
{
	OnTeamChanged.Broadcast(TeamId);
}
