// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Projectile.generated.h"

class UProjectileMovementComponent;


UCLASS()
class TOWEROFFENSE_API AProjectile : public AActor
{
	GENERATED_BODY()

public:
	AProjectile();
	
	virtual void Tick(float DeltaTime) override;	
	virtual void PostInitializeComponents() override;
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	UFUNCTION()
	void OnHit(AActor* SelfActor, AActor* OtherActor, FVector NormalImpulse, const FHitResult& Hit);
		
	UFUNCTION(BlueprintCallable)
	void FireProjectile(AActor* InOwner, const FTransform& InTransform);
	
	UFUNCTION(BlueprintCallable)
	void DeactivateProjectile(const FVector& LastLocation);
	
	UFUNCTION(BlueprintImplementableEvent)
	void SpawnExplosionEffects(const FVector& Location);
	
protected:
	virtual void BeginPlay() override;
	virtual void OnRep_Owner() override;
	
	UFUNCTION()
	void OnRep_ExplosionLocation();
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> ProjectileMesh = nullptr;
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	TObjectPtr<UProjectileMovementComponent> ProjectileMovementComponent = nullptr;
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	float ProjectileDamage = 30.0f;
	
	UPROPERTY(ReplicatedUsing = OnRep_ExplosionLocation)
	FVector ExplosionLocation = FVector(0.0f, 0.0f, 0.0f);
};
