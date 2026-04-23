// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_Fire.h"

#include "AIController.h"
#include "TowerOffense/TowerPawn/TowerPawn.h"

UBTTask_Fire::UBTTask_Fire()
{
	NodeName = "Fire";
}

EBTNodeResult::Type UBTTask_Fire::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIC = OwnerComp.GetAIOwner();
	if (!AIC) return EBTNodeResult::Failed;
	
	ATowerPawn* TowerPawn = Cast<ATowerPawn>(AIC->GetPawn());
	if (!TowerPawn) return EBTNodeResult::Failed;
	
	TowerPawn->Fire();	
	return EBTNodeResult::Succeeded;
}
