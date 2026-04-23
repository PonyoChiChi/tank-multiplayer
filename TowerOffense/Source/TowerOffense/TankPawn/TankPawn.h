// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TowerOffense/TurretPawn/TurretPawn.h"
#include "TankPawn.generated.h"

class UCameraComponent;
class USpringArmComponent;


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTurningSignature, bool, bIsTurning);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMovingSignature, bool, bIsMoving);


USTRUCT()
struct FMoveInput
{
	GENERATED_BODY()
	
	UPROPERTY()
	float Timestamp;
	
	UPROPERTY()
	float MoveValue;
	
	UPROPERTY()
	float TurnValue;
	
	UPROPERTY()
	float DeltaTime;
};


UCLASS()
class TOWEROFFENSE_API ATankPawn : public ATurretPawn
{
	GENERATED_BODY()

public:
	ATankPawn();
	
	virtual void Tick(float DeltaTime) override;
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	UFUNCTION(BlueprintCallable)
	void HandleMovementInput();
	
	UFUNCTION(BlueprintCallable)
	void SetTurnValue(float Value) { CachedTurnAxis = Value; }
	
	UFUNCTION(BlueprintCallable)
	void SetMoveValue(float Value) { CachedMoveAxis = Value; }
	
	UFUNCTION(Client, Unreliable)
	void Client_AcknowledgeMove(float LastProcessedTimestamp, FVector ServerLocation, 
		FRotator ServerRotation, float ServerMoveTime, float ServerTurnTime);
	
	// UFUNCTION(NetMulticast, Unreliable, BlueprintCallable)
	// void Multi_Move(float Value, const float ElapsedTime);
	
	// UFUNCTION(Server, Unreliable, BlueprintCallable)
	// void Server_Move(float Value, const float ElapsedTime);
	
	UFUNCTION(BlueprintCallable)
	void Move(float Value, const float ElapsedTime);
	
	// UFUNCTION(NetMulticast, Unreliable, BlueprintCallable)
	// void Multi_Turn(float Value, const float ElapsedTime);
	
	// UFUNCTION(Server, Unreliable, BlueprintCallable)
	// void Server_Turn(float Value, const float ElapsedTime);
	
	UFUNCTION(BlueprintCallable)
	void Turn(float Value, const float ElapsedTime);
	
	UPROPERTY(BlueprintAssignable)
	FOnMovingSignature OnMoving;
	
	UPROPERTY(BlueprintAssignable)
	FOnTurningSignature OnTurning;
	
protected:
	virtual void BeginPlay() override;
	
	void PerformMove(FMoveInput Move);
	
	UFUNCTION(Server, Unreliable)
	void Server_ProcessMove(FMoveInput Move);
	
	UFUNCTION(Server, Reliable, BlueprintCallable)
	void Server_SetIsMoving(bool Value);
	
	UFUNCTION(Server, Reliable, BlueprintCallable)
	void Server_SetIsTurning(bool Value);
	
	UFUNCTION()
	void OnRep_bIsMoving(bool bOldIsMoving);
	
	UFUNCTION()
	void OnRep_bIsTurning(bool bOldIsTurning);
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	TObjectPtr<USpringArmComponent> SpringArm = nullptr;
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	TObjectPtr<UCameraComponent> Camera = nullptr;
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	float MovementSpeed = 50.0f;
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	float MovementAccelerationDuration = 5.0f;
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	float RotationSpeed = 5.0f;
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	float RotationAccelerationDuration = 1.0f;
	
	UPROPERTY(BlueprintReadWrite, ReplicatedUsing = OnRep_bIsMoving)
	bool bIsMoving = false;
	
	UPROPERTY(BlueprintReadWrite, ReplicatedUsing = OnRep_bIsTurning)
	bool bIsTurning = false;
	
private:
	float CachedMoveAxis = 0.0f;
	float CachedTurnAxis = 0.0f;
	float MoveTimeAccumulator = 0.0f;
	float TurnTimeAccumulator = 0.0f;
	
	UPROPERTY()
	TArray<FMoveInput> PendingMoves;
};
