// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTDecorator.h"
#include "BTDecorator_LookingAtTarget.generated.h"

/**
 * 
 */
UCLASS()
class TOWEROFFENSE_API UBTDecorator_LookingAtTarget : public UBTDecorator
{
	GENERATED_BODY()

public:
	UBTDecorator_LookingAtTarget();
	
protected:
	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;
	
	UPROPERTY(EditAnywhere)
	FBlackboardKeySelector TargetKey;
	
	UPROPERTY(EditAnywhere)
	FBlackboardKeySelector AcceptableAngleKey;
};
