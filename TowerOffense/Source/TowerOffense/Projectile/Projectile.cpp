// Fill out your copyright notice in the Description page of Project Settings.


#include "Projectile.h"

#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"


AProjectile::AProjectile()
{
	bReplicates = true;
	AProjectile::SetReplicateMovement(true);
	
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;
	AProjectile::SetLifeSpan(1.0f);
	
	RootComponent = CreateDefaultSubobject<USceneComponent>("RootComponent");
	
	ProjectileMesh = CreateDefaultSubobject<UStaticMeshComponent>("ProjectileMesh");
	ProjectileMesh->SetupAttachment(RootComponent);
	
	ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>("ProjectileMovementComponent");
	ProjectileMovementComponent->SetUpdatedComponent(ProjectileMesh);
	ProjectileMovementComponent->InitialSpeed = 3000.0f;
	ProjectileMovementComponent->MaxSpeed = 3000.0f;
	ProjectileMovementComponent->bRotationFollowsVelocity = true;
	ProjectileMovementComponent->ProjectileGravityScale = 0.0f;
}

void AProjectile::BeginPlay()
{
	Super::BeginPlay();
	
	OnActorHit.AddUniqueDynamic(this, &AProjectile::OnHit);
}

void AProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AProjectile::PostInitializeComponents()
{
	Super::PostInitializeComponents();
}

void AProjectile::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(AProjectile, ExplosionLocation);
}

void AProjectile::OnRep_Owner()
{
	Super::OnRep_Owner();
	
	if (GetOwner())
	{
		ProjectileMesh->IgnoreActorWhenMoving(GetOwner(), true);
	}
}

void AProjectile::OnRep_ExplosionLocation()
{
	SpawnExplosionEffects(ExplosionLocation);
}

void AProjectile::OnHit(AActor* SelfActor, AActor* OtherActor, FVector NormalImpulse, const FHitResult& Hit)
{
	if (HasAuthority())
	{
		if (OtherActor)
		{
			AController* EventInstigatorController = GetInstigatorController();
			TSubclassOf<UDamageType> DamageType = UDamageType::StaticClass();
		
			UGameplayStatics::ApplyDamage(OtherActor, ProjectileDamage, EventInstigatorController, 
				this, DamageType);
			
			DeactivateProjectile(Hit.ImpactPoint);
		}
	}
}

void AProjectile::FireProjectile(AActor* InOwner, const FTransform& InTransform)
{
	Owner = InOwner;
	ProjectileMesh->IgnoreActorWhenMoving(InOwner, true);
	ProjectileMovementComponent->Velocity = InTransform.GetRotation().Vector() * ProjectileMovementComponent->InitialSpeed;
}

void AProjectile::DeactivateProjectile(const FVector& LastLocation)
{
	if (HasAuthority())
	{
		ExplosionLocation = LastLocation;
		SetActorHiddenInGame(true);
		SetActorEnableCollision(false);
		SetLifeSpan(.1f);
		
		if (!IsRunningDedicatedServer())
		{
			SpawnExplosionEffects(ExplosionLocation);
		}
	}
	
	// if (HasAuthority())
	// {
		// Destroy();
	// }
}

