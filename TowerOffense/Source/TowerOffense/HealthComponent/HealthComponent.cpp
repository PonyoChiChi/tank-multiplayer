// Fill out your copyright notice in the Description page of Project Settings.


#include "HealthComponent.h"

#include "Net/UnrealNetwork.h"
#include "TowerOffense/TowerOffencePlayerState.h"
#include "TowerOffense/Projectile/Projectile.h"


class AProjectile;

UHealthComponent::UHealthComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void UHealthComponent::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(UHealthComponent, Health);
}

void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();
	
	Health = MaxHealth;
	OnHealthChanged.Broadcast(this, GetOwner());
	
	GetOwner()->OnTakeAnyDamage.AddDynamic(this, &UHealthComponent::OnTakeDamage);
}

void UHealthComponent::OnRep_Health(float OldValue)
{
	OnHealthChanged.Broadcast(this, GetOwner());
}

void UHealthComponent::OnTakeDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType,
                                    AController* InstigatedBy, AActor* DamageCauser)
{
	if (AProjectile* Projectile = Cast<AProjectile>(DamageCauser))
	{
		if (!IsSameTeam(DamagedActor, Projectile->GetOwner()))
		{
			HandleDamage(Damage);
		}		
	}	
}

void UHealthComponent::TriggerDeath() const
{
	OnDeathStarted.Broadcast(this, GetOwner());
	OnDeathFinished.Broadcast(this, GetOwner());
}

void UHealthComponent::HandleDamage(float Damage)
{
	Health -= Damage;
	OnHealthChanged.Broadcast(this, GetOwner());
	
	if (Health <= 0.0f)
	{
		TriggerDeath();
	}
}

bool UHealthComponent::IsSameTeam(AActor* ActorA, AActor* ActorB)
{
	APawn* PawnA = Cast<APawn>(ActorA);
	APawn* PawnB = Cast<APawn>(ActorB);
	if (!PawnA || !PawnB) return false;
	
	if (ATowerOffencePlayerState* PSA = PawnA->GetPlayerState<ATowerOffencePlayerState>())
	{
		if (ATowerOffencePlayerState* PSB = PawnB->GetPlayerState<ATowerOffencePlayerState>())
		{
			return PSA->GetTeamId() == PSB->GetTeamId();
		}
	}
	return false;
}



