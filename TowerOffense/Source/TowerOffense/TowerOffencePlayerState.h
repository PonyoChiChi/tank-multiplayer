// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "TowerOffencePlayerState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTeamChangedSignature, int32, TeamId);


/**
 * 
 */
UCLASS()
class TOWEROFFENSE_API ATowerOffencePlayerState : public APlayerState
{
	GENERATED_BODY()
	
public:
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	UFUNCTION(BlueprintCallable)
	int32 GetTeamId() const { return TeamId; }
	
	UFUNCTION(Server, Reliable, BlueprintCallable)
	void Server_SetTeamId(int32 Id);
	
	UFUNCTION()
	void OnRep_TeamId();

	UPROPERTY(BlueprintAssignable)
	FOnTeamChangedSignature OnTeamChanged;
	
private:
	UFUNCTION()
	void SetTeamId(int32 Id) { TeamId = Id; }
	
	UPROPERTY(ReplicatedUsing = OnRep_TeamId)
	int32 TeamId = 0;
};
