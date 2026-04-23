// Fill out your copyright notice in the Description page of Project Settings.


#include "TurretPawn.h"

#include "Components/CapsuleComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Net/UnrealNetwork.h"
#include "TowerOffense/TowerOffencePlayerState.h"
#include "TowerOffense/GameMode/TowerOffenceGameMode.h"
#include "TowerOffense/GameState/TowerOffenceGameState.h"
#include "TowerOffense/HealthComponent/HealthComponent.h"
#include "TowerOffense/Projectile/Projectile.h"


#if WITH_EDITOR
void ATurretPawn::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);

	const FName PropName = PropertyChangedEvent.Property
		? PropertyChangedEvent.Property->GetFName()
		: NAME_None;

	if (PropName == GET_MEMBER_NAME_CHECKED(ATurretPawn, MaterialSlotName))
	{
		MaterialParameterName = NAME_None;
		
		FPropertyChangedEvent RefreshEvent(
			FindFProperty<FProperty>(ATurretPawn::StaticClass(),
			GET_MEMBER_NAME_CHECKED(ATurretPawn, MaterialParameterName))
		);
		Super::PostEditChangeProperty(RefreshEvent);
	}
}

#endif

// ==================================================================================
// 
// ==================================================================================

ATurretPawn::ATurretPawn()
{
	bReplicates = true;
	ATurretPawn::SetReplicateMovement(true);
	
	PrimaryActorTick.bCanEverTick = true;
	
	Capsule = CreateDefaultSubobject<UCapsuleComponent>(FName("Capsule"));
	Capsule->SetCollisionProfileName(UCollisionProfile::BlockAllDynamic_ProfileName);
	RootComponent = Capsule;
	
	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(FName("BaseMesh"));
	BaseMesh->SetupAttachment(RootComponent);
	
	TurretMesh = CreateDefaultSubobject<UStaticMeshComponent>(FName("TurretMesh"));
	TurretMesh->SetupAttachment(RootComponent);
	
	ProjectileSpawnPoint = CreateDefaultSubobject<USceneComponent>(FName("ProjectileSpawnPoint"));
	ProjectileSpawnPoint->SetupAttachment(TurretMesh);
	
	HealthComponent = CreateDefaultSubobject<UHealthComponent>(FName("HealthComponent"));
}

void ATurretPawn::Multi_RotateTurret_Implementation(const FVector TargetLocation, const float DeltaTime)
{
	RotateTurret(TargetLocation, DeltaTime);
}

void ATurretPawn::Server_RotateTurret_Implementation(const FVector TargetLocation, const float DeltaTime)
{
	Multi_RotateTurret(TargetLocation, DeltaTime);
}

void ATurretPawn::RotateTurret(const FVector TargetLocation, const float DeltaTime)
{
	if (bDrawDebug)
	{
		DrawDebugSphere(GetWorld(), TargetLocation, 50, 8, FColor(255,255,255), false, .0f, 0, 2);
	}

	FRotator CurrentRotation = TurretMesh->GetComponentRotation();
	FRotator TargetRotation = UKismetMathLibrary::FindLookAtRotation(GetActorLocation(), TargetLocation);
	FRotator SmoothRotation = FMath::RInterpTo(CurrentRotation, TargetRotation, DeltaTime, TurretRotationSpeed);
	TurretMesh->SetWorldRotation(FRotator(.0f, SmoothRotation.Yaw, .0f));
}

void ATurretPawn::RotateTurretToCursor(const float DeltaTime)
{
	APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
	if (PlayerController->GetPawn() != this) return;
	
	FHitResult Result;
	PlayerController->GetHitResultUnderCursor(ECC_WorldDynamic, false, Result);
	
	if (!Result.bBlockingHit) return;
	Server_RotateTurret(Result.ImpactPoint, DeltaTime);
}

void ATurretPawn::RotateTurretToPlayer(const float DeltaTime, APawn* Pawn)
{
	if (!Pawn) return;	
	Server_RotateTurret(Pawn->GetActorLocation(), DeltaTime);
}

bool ATurretPawn::IsFacingTarget(const AActor* TargetActor, const float AcceptableAngle) const
{
	if (!TargetActor) return false;
	
	// UE_LOG(LogTemp, Error, TEXT("TargetActor = %s"), *TargetActor->GetName());
	FVector ForwardVector = TurretMesh->GetForwardVector();
	FVector NormDirectionToTarget = (TargetActor->GetActorLocation() - GetActorLocation()).GetSafeNormal();
	float DotRes = FVector::DotProduct(ForwardVector, NormDirectionToTarget);
	float CosThreshold = FMath::Cos(FMath::DegreesToRadians(AcceptableAngle));
	
	return DotRes >= CosThreshold;
}

void ATurretPawn::Server_Fire_Implementation()
{
	if (CurrentAmmo <= 0)
	{
		CurrentAmmo = MaxAmmoCount;
		OnCurrentAmmoChanged.Broadcast(CurrentAmmo);
	}	
	CurrentAmmo--;
	SpawnProjectile();
	BurstCounter++;
	
	OnCurrentAmmoChanged.Broadcast(CurrentAmmo);
	OnFire.Broadcast(this);	
}

void ATurretPawn::Fire()
{
	// UE_LOG(LogTemp, Warning, TEXT("Fire"));
	
	// if (CurrentAmmo > 0)
	// {
	OnFire.Broadcast(this);
	Server_Fire();
	// }
}

void ATurretPawn::BeginPlay()
{
	Super::BeginPlay();
	
	if (HasAuthority())
	{
		CurrentAmmo = MaxAmmoCount;
		OnCurrentAmmoChanged.Broadcast(CurrentAmmo);
	}
	
	HealthComponent->OnDeathFinished.AddUniqueDynamic(this, &ATurretPawn::OnDeathFinishedEvent);
	
	if (ATowerOffenceGameMode* GM = GetWorld()->GetAuthGameMode<ATowerOffenceGameMode>())
	{
		GM->OnTurretSpawn(this, HealthComponent);
	}
}

void ATurretPawn::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	
	SetupPawnTeam();
}

void ATurretPawn::OnRep_BurstCounter(int32 OldValue)
{
	if (IsLocallyControlled()) return;
	
	int32 ShotsToPlay = BurstCounter - OldValue;
	for (int32 i = 0; i < ShotsToPlay; i++)
	{
		OnFire.Broadcast(this);
	}
}

void ATurretPawn::OnRep_CurrentAmmo(int32 OldValue)
{
	OnCurrentAmmoChanged.Broadcast(CurrentAmmo);
}

TArray<FName> ATurretPawn::GetMaterialSlotOptions() const
{
	return BaseMesh->GetMaterialSlotNames();
}

TArray<FName> ATurretPawn::GetMaterialParameterNames() const
{
	TArray<FName> Parameters;
	
	if (MaterialSlotName != NAME_None)
	{
		TArray<FMaterialParameterInfo> ParamInfos;
		TArray<FGuid> ParamIds;
		BaseMesh->GetMaterialByName(MaterialSlotName)->GetAllVectorParameterInfo(ParamInfos, ParamIds);
		
		for (auto& ParamInfo : ParamInfos)
		{
			Parameters.Add(ParamInfo.Name);
		}	
	}
	return Parameters;
}

float ATurretPawn::GetInterpAlpha(float Duration, const float ElapsedTime, bool bSmooth)
{
	const float Alpha = FMath::Clamp(ElapsedTime / Duration, 0.0f, 1.0f);
	
	if (!bSmooth) return FMath::Lerp(0.0f, 1.0f, Alpha);
	return FMath::InterpEaseInOut(0.0f, 1.0f, Alpha, 1.5f);
}

void ATurretPawn::OnTeamChangedEvent(int32 TeamId)
{
	SetTeamColor(TeamId);
}

void ATurretPawn::SetTeamColor(int32 Id)
{
	if (ATowerOffenceGameState* GS = GetWorld()->GetGameState<ATowerOffenceGameState>())
	{
		if (Id < 0 || Id >= GS->TeamColors.Num()) return;
		
		TeamColor = GS->TeamColors[Id];
		if (TeamMaterialDynamic)
		{
			TeamMaterialDynamic->SetVectorParameterValue(MaterialParameterName, TeamColor);
		}
	}
}

void ATurretPawn::SetupTurretPawn()
{	
	if (MaterialParameterName != NAME_None && BaseMesh && !TeamMaterialDynamic)
	{
		TeamMaterialDynamic = UMaterialInstanceDynamic::Create(BaseMesh->GetMaterialByName(MaterialSlotName), this);
		TeamMaterialDynamic->SetVectorParameterValue(MaterialParameterName, TeamColor);
		BaseMesh->SetMaterialByName(MaterialSlotName, TeamMaterialDynamic);
		TurretMesh->SetMaterialByName(MaterialSlotName, TeamMaterialDynamic);
	}	
}

void ATurretPawn::SetupPawnTeam()
{
	if (ATowerOffencePlayerState* PS = GetPlayerState<ATowerOffencePlayerState>())
	{
		SetTeamColor(PS->GetTeamId());
		PS->OnTeamChanged.AddUniqueDynamic(this, &ATurretPawn::OnTeamChangedEvent);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Failed: GetPlayerState"));
	}
}

void ATurretPawn::SpawnProjectile()
{
	if (!HasAuthority()) return;
	
	if (UWorld* World = GetWorld())
	{
		if (bDrawDebug)
		{
			DrawDebugSphere(GetWorld(), ProjectileSpawnPoint->GetComponentLocation(), 30, 8, FColor(0,255,0), false, .0f, 0, 2);
		}
		FTransform MuzzleTransform = ProjectileSpawnPoint->GetComponentTransform();
		TObjectPtr<AProjectile> Projectile = World->SpawnActor<AProjectile>(ProjectileClass, MuzzleTransform.GetLocation(), MuzzleTransform.GetRotation().Rotator());
		Projectile->SetOwner(this);
		Projectile->FireProjectile(this, MuzzleTransform);
	}
}

void ATurretPawn::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	
	SetupTurretPawn();
}

void ATurretPawn::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	
	SetupTurretPawn();
}

void ATurretPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void ATurretPawn::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(ATurretPawn, BurstCounter);
	DOREPLIFETIME_CONDITION(ATurretPawn, CurrentAmmo, COND_OwnerOnly);
	
}

void ATurretPawn::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	
	SetupPawnTeam();
}

void ATurretPawn::OnDeathFinishedEvent(const UHealthComponent* HealthComp, AActor* ComponentOwner)
{
	Destroy();
}

