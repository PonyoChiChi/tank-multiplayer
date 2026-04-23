// Fill out your copyright notice in the Description page of Project Settings.


#include "BTDecorator_LookingAtTarget.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "TowerOffense/TowerPawn/TowerPawn.h"


UBTDecorator_LookingAtTarget::UBTDecorator_LookingAtTarget()
{
	NodeName = "Looking At Target";
}

bool UBTDecorator_LookingAtTarget::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp,
	uint8* NodeMemory) const
{
	UBlackboardComponent* BBC = OwnerComp.GetBlackboardComponent();	
	AAIController* AIC = OwnerComp.GetAIOwner();
	if (!BBC || !AIC) return false;
	
	ATowerPawn* TowerPawn = Cast<ATowerPawn>(AIC->GetPawn());
	AActor* Target = Cast<AActor>(BBC->GetValueAsObject(TargetKey.SelectedKeyName));
	float AcceptableAngle = BBC->GetValueAsFloat(AcceptableAngleKey.SelectedKeyName);
	if (!Target || !TowerPawn) return false;
	
	return TowerPawn->IsFacingTarget(Target, AcceptableAngle);
}
