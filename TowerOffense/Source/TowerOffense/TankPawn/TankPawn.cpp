// Fill out your copyright notice in the Description page of Project Settings.


#include "TankPawn.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Net/UnrealNetwork.h"


ATankPawn::ATankPawn()
{
	bReplicates = true;
	ATankPawn::SetReplicateMovement(true);
	PrimaryActorTick.bCanEverTick = true;
	
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(FName("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);
	
	Camera = CreateDefaultSubobject<UCameraComponent>(FName("Camera"));
	Camera->SetupAttachment(SpringArm);
}

void ATankPawn::BeginPlay()
{
	Super::BeginPlay();
}

void ATankPawn::PerformMove(FMoveInput InMove)
{
	// move elapsed time
	if (!FMath::IsNearlyZero(InMove.MoveValue))
	{
		MoveTimeAccumulator += InMove.DeltaTime;
	}
	else
	{
		MoveTimeAccumulator -= InMove.DeltaTime;
	}
	MoveTimeAccumulator = FMath::Clamp(MoveTimeAccumulator, 0.0f, MovementAccelerationDuration);
	
	// turn elapsed time
	if (!FMath::IsNearlyZero(InMove.TurnValue))
	{
		TurnTimeAccumulator += InMove.DeltaTime;
	}
	else
	{
		TurnTimeAccumulator -= InMove.DeltaTime;
	}
	TurnTimeAccumulator = FMath::Clamp(TurnTimeAccumulator, 0.0f, MovementAccelerationDuration);
	
	// turn || move
	bool bIsCurrentlyTurning = !FMath::IsNearlyZero(InMove.TurnValue);	
	if (bIsCurrentlyTurning)
	{
		const float SmoothAlpha = GetInterpAlpha(RotationAccelerationDuration, TurnTimeAccumulator);
		AddActorLocalRotation(
			FRotator(0.0f, InMove.TurnValue * RotationSpeed * SmoothAlpha, 0.0f), 
			true);
	}
	else if (!FMath::IsNearlyZero(InMove.MoveValue))
	{
		const float SmoothAlpha = GetInterpAlpha(MovementAccelerationDuration, MoveTimeAccumulator);
		AddActorLocalOffset(
			FVector(0.0f, InMove.MoveValue * MovementSpeed * SmoothAlpha, 0.0f), 
			true);
	}
	
	bool bNewIsMoving = !bIsCurrentlyTurning && !FMath::IsNearlyZero(InMove.MoveValue);
	bool bNewIsTurning = bIsCurrentlyTurning;	
	if (HasAuthority())
	{
		if (bIsMoving != bNewIsMoving)
		{
			bool bOldIsMoving = bIsMoving;
			bIsMoving = bNewIsMoving;
			OnRep_bIsMoving(bOldIsMoving);
		}	
		
		if (bIsTurning != bNewIsTurning)
		{
			bool bOldIsTurning = bIsTurning;
			bIsTurning = bIsCurrentlyTurning;
			OnRep_bIsTurning(bOldIsTurning);
		}
	}
}

void ATankPawn::Server_ProcessMove_Implementation(FMoveInput Move)
{
	if (!IsLocallyControlled())
	{
		PerformMove(Move);
	}	
	
	// if (PendingMoves.Num() > 100) PendingMoves.RemoveAt(0);
	Client_AcknowledgeMove(Move.Timestamp, GetActorLocation(), GetActorRotation(), 
		MoveTimeAccumulator, TurnTimeAccumulator);
}

void ATankPawn::Server_SetIsMoving_Implementation(bool Value)
{
	bIsMoving = Value;
	OnMoving.Broadcast(bIsMoving);
}

void ATankPawn::Server_SetIsTurning_Implementation(bool Value)
{
	bIsTurning = Value;
	OnTurning.Broadcast(bIsTurning);
}

void ATankPawn::OnRep_bIsMoving(bool bOldIsMoving)
{
	OnMoving.Broadcast(bIsMoving);
}

void ATankPawn::OnRep_bIsTurning(bool bOldIsTurning)
{
	OnTurning.Broadcast(bIsTurning);
}

void ATankPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	RotateTurretToCursor(DeltaTime);
	
	bool bHasInput = !FMath::IsNearlyZero(CachedMoveAxis) || !FMath::IsNearlyZero(CachedTurnAxis);
	bool bIsMovingRightNow = !FMath::IsNearlyZero(MoveTimeAccumulator) || !FMath::IsNearlyZero(TurnTimeAccumulator);
	if (bHasInput || bIsMovingRightNow)
	{
		HandleMovementInput();
	}
}

void ATankPawn::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(ATankPawn, bIsMoving);
	DOREPLIFETIME(ATankPawn, bIsTurning);
}

void ATankPawn::HandleMovementInput()
{
	if (!IsLocallyControlled()) return;
	
	FMoveInput NewMove;
	NewMove.Timestamp = GetWorld()->GetTimeSeconds();
	NewMove.MoveValue = CachedMoveAxis;
	NewMove.TurnValue = CachedTurnAxis;
	NewMove.DeltaTime = GetWorld()->GetDeltaSeconds();
	
	PerformMove(NewMove);
	PendingMoves.Add(NewMove);
	Server_ProcessMove(NewMove);
}

void ATankPawn::Client_AcknowledgeMove_Implementation(
	float LastProcessedTimestamp, 
	FVector ServerLocation,
	FRotator ServerRotation,
	float ServerMoveTime,
	float ServerTurnTime)
{
	PendingMoves.RemoveAll([LastProcessedTimestamp] (const FMoveInput& Move)
	{
		return LastProcessedTimestamp >= Move.Timestamp;
	});
	
	float Distance = FVector::Dist(GetActorLocation(), ServerLocation);
	float ClientErrorTolerance = 5.0f;
	if (Distance > ClientErrorTolerance)
	{
		MoveTimeAccumulator = ServerMoveTime;
		TurnTimeAccumulator = ServerTurnTime;
		
		SetActorLocationAndRotation(ServerLocation, ServerRotation);
		
		for (const FMoveInput& RemainingMove : PendingMoves)
		{
			PerformMove(RemainingMove);
		}
	}
}

// void ATankPawn::Multi_Move_Implementation(float Value, const float ElapsedTime)
// {
// 	Move(Value, ElapsedTime);
// }

// void ATankPawn::Server_Move_Implementation(float Value, const float ElapsedTime)
// {	
// 	Multi_Move(Value, ElapsedTime);
// }

void ATankPawn::Move(float Value, const float ElapsedTime)
{
	if (bIsMoving)
	{
		Value = bIsTurning ? 0.0f : Value;
		const float SmoothAlpha = GetInterpAlpha(MovementAccelerationDuration, ElapsedTime);
		AddActorLocalOffset(
			FVector(0.0f, Value * MovementSpeed * SmoothAlpha, 0.0f), 
			true);
	}
}

// void ATankPawn::Multi_Turn_Implementation(float Value, const float ElapsedTime)
// {
// 	Turn(Value, ElapsedTime);
// }

// void ATankPawn::Server_Turn_Implementation(float Value, const float ElapsedTime)
// {
// 	Multi_Turn(Value, ElapsedTime);
// }

void ATankPawn::Turn(float Value, const float ElapsedTime)
{
	const float SmoothAlpha = GetInterpAlpha(RotationAccelerationDuration, ElapsedTime);
	AddActorLocalRotation(
		FRotator(0.0f, Value * RotationSpeed * SmoothAlpha, 0.0f), 
		true);
}

