// Fill out your copyright notice in the Description page of Project Settings.


#include "TowerPawn.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Components/SphereComponent.h"
#include "Net/UnrealNetwork.h"


ATowerPawn::ATowerPawn()
{
	bReplicates = true;
	
	PrimaryActorTick.bCanEverTick = true;
	
	CollisionSphere = CreateDefaultSubobject<USphereComponent>(FName("CollisionSphere"));
	CollisionSphere->SetupAttachment(RootComponent);
	CollisionSphere->SetSphereRadius(ShootingRange);
}

void ATowerPawn::BeginPlay()
{
	Super::BeginPlay();
	SetActorTickEnabled(false);
	
	CollisionSphere->OnComponentBeginOverlap.AddUniqueDynamic(this, &ATowerPawn::OnBeginOverlap);
	CollisionSphere->OnComponentEndOverlap.AddUniqueDynamic(this, &ATowerPawn::OnEndOverlap);
}

void ATowerPawn::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(ATowerPawn, CurrentTargetPlayerPawn);
}

void ATowerPawn::OnBeginOverlap(UPrimitiveComponent* OnComponentEndOverlap, AActor* OtherActor,
                                UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor == this) return;
	
	// UE_LOG(LogTemp, Error, TEXT("OnBeginOverlap"));
	
	SetTargetDetected(OtherActor);
	// StartShooting(OtherActor);
}

void ATowerPawn::OnEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, 
	UPrimitiveComponent* OtherComp,	int32 OtherBodyIndex)
{
	// UE_LOG(LogTemp, Error, TEXT("OnEndOverlap"));
		
	if (OtherActor && OtherActor == CurrentTargetPlayerPawn)
	{
		SetTargetDetected(nullptr);
		
		if (TargetActors.Num() != 0)
		{
			if (TargetActors[0])
			{
				SetTargetDetected(TargetActors[0]);
			}		
		}	
		// EndShooting(OtherActor);
	}	
}

void ATowerPawn::SetTargetDetected(AActor* Target)
{
	if (!Target)
	{
		SetActorTickEnabled(false);
		
		if (HasAuthority())
		{
			TargetActors.Remove(CurrentTargetPlayerPawn);
			// UE_LOG(LogTemp, Error, TEXT("Remove TargetActors.Num = %d"), TargetActors.Num());
			
			CurrentTargetPlayerPawn = nullptr;
			SetBehaviorTreeTarget(nullptr);
		}		
		return;
	}
	
	// target detected
	if (APawn* Pawn = Cast<APawn>(Target))
	{
		if (Pawn->IsPlayerControlled())
		{
			SetActorTickEnabled(true);
			
			if (HasAuthority())
			{
				TargetActors.AddUnique(Pawn);
				// UE_LOG(LogTemp, Error, TEXT("AddUnique TargetActors.Num = %d"), TargetActors.Num());
				
				if (!CurrentTargetPlayerPawn)
				{
					CurrentTargetPlayerPawn = Pawn;
					SetBehaviorTreeTarget(Target);
				}				
			}			
		}
	}
}

void ATowerPawn::SetBehaviorTreeTarget(AActor* OtherActor)
{
	AAIController* AIC = GetController<AAIController>();
	if (!AIC) return;
	
	UBlackboardComponent* BBC = AIC->GetBlackboardComponent();
	if (!BBC) return;
	
	BBC->SetValueAsObject(FName("Target"), OtherActor);
}

void ATowerPawn::StartShooting(AActor* Target)
{
	// UE_LOG(LogTemp, Warning, TEXT("StartShooting"));
	if (!Target) return;
	GetWorldTimerManager().SetTimer(ShootingHandle, this, &ATowerPawn::Fire, ShootingTimeInterval, true);
}

void ATowerPawn::EndShooting(AActor* Target)
{
	// UE_LOG(LogTemp, Warning, TEXT("EndShooting"));
	if (!Target) return;
	GetWorldTimerManager().ClearTimer(ShootingHandle);
}

void ATowerPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	// if (IsValid(CurrentTargetPlayerPawn) && HasAuthority())
	// {
	// 	RotateTurretToPlayer(DeltaTime, CurrentTargetPlayerPawn);
	// }
}

void ATowerPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

