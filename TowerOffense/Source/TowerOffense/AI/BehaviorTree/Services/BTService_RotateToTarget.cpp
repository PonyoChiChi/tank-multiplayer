// Fill out your copyright notice in the Description page of Project Settings.


#include "BTService_RotateToTarget.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "TowerOffense/TowerPawn/TowerPawn.h"


UBTService_RotateToTarget::UBTService_RotateToTarget()
{
	NodeName = "Update Rotation";
	bNotifyTick = true;
	Interval = .05f;
	RandomDeviation = .0f;
}

void UBTService_RotateToTarget::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
	
	UBlackboardComponent* BBC = OwnerComp.GetBlackboardComponent();	
	AAIController* AIC = OwnerComp.GetAIOwner();
	if (!BBC || !AIC) return;
	
	ATowerPawn* TowerPawn = Cast<ATowerPawn>(AIC->GetPawn());
	APawn* Target = Cast<APawn>(BBC->GetValueAsObject(TargetKey.SelectedKeyName));
	if (!TowerPawn || !Target) return;
	
	TowerPawn->RotateTurretToPlayer(DeltaSeconds, Target);
}
