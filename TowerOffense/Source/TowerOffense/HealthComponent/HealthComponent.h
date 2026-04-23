// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TowerOffense/Projectile/Projectile.h"
#include "HealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealthComponentUpdateSignature, const UHealthComponent*, HealthComponent, AActor*, Owner);


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class TOWEROFFENSE_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UHealthComponent();
	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	UPROPERTY(BlueprintAssignable)
	FOnHealthComponentUpdateSignature OnDeathStarted;
	
	UPROPERTY(BlueprintAssignable)
	FOnHealthComponentUpdateSignature OnDeathFinished;
	
	UPROPERTY(BlueprintAssignable)
	FOnHealthComponentUpdateSignature OnHealthChanged;

protected:
	virtual void BeginPlay() override;
	
	UFUNCTION()
	void OnRep_Health(float OldValue);
	
	UFUNCTION()
	void OnTakeDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, 
		AController* InstigatedBy, AActor* DamageCauser);
		
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Health)
	float Health = .0f;
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	float MaxHealth = 100.0f;
	
private:
	void TriggerDeath() const;
	void HandleDamage(float Damage);
	bool IsSameTeam(AActor* ActorA, AActor* ActorB);
};
