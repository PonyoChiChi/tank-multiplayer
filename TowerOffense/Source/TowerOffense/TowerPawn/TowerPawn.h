// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

class USphereComponent;

#include "CoreMinimal.h"
#include "TowerOffense/TurretPawn/TurretPawn.h"
#include "TowerPawn.generated.h"


UCLASS()
class TOWEROFFENSE_API ATowerPawn : public ATurretPawn
{
	GENERATED_BODY()

public:
	ATowerPawn();
	
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
protected:	
	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	UFUNCTION()
	void OnBeginOverlap(
		UPrimitiveComponent* OnComponentEndOverlap, 
		AActor* OtherActor, 
		UPrimitiveComponent* OtherComp, 
		int32 OtherBodyIndex, 
		bool bFromSweep, 
		const FHitResult& SweepResult);
	
	UFUNCTION()
	void OnEndOverlap(
		UPrimitiveComponent* OverlappedComp, 
		AActor* OtherActor, 
		UPrimitiveComponent* OtherComp, 
		int32 OtherBodyIndex);
	
	UFUNCTION()
	void OnRep_TargetPlayerPawn() { SetTargetDetected(CurrentTargetPlayerPawn); }

	UFUNCTION(BlueprintCallable)
	void SetTargetDetected(AActor* Target);
	
	UFUNCTION(BlueprintCallable)
	void SetBehaviorTreeTarget(AActor* OtherActor);
	
	UFUNCTION(BlueprintCallable)
	void StartShooting(AActor* Target);
	
	UFUNCTION(BlueprintCallable)
	void EndShooting(AActor* Target);
	
	// =========================================
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	TObjectPtr<USphereComponent> CollisionSphere = nullptr;
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	float ShootingRange = 2000.0f;
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	float ShootingTimeInterval = .5f;
	
	UPROPERTY(BlueprintReadOnly)
	FTimerHandle ShootingHandle;
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_TargetPlayerPawn)
    TObjectPtr<APawn> CurrentTargetPlayerPawn = nullptr;
	
	UPROPERTY()
	TArray<AActor*> TargetActors;
};
