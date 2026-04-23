// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "TurretPawn.generated.h"

class UBlackboardComponent;
class UHealthComponent;
class AProjectile;
class UCapsuleComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFireSignature, ATurretPawn*, Owner);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCurrentAmmoChangedSignature, int32, CurrentAmmoCount);


UCLASS()
class TOWEROFFENSE_API ATurretPawn : public APawn
{
	GENERATED_BODY()

public:
#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif
	
	ATurretPawn();
	
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void PostInitializeComponents() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void PossessedBy(AController* NewController) override;
	
	UFUNCTION(NetMulticast, Unreliable, BlueprintCallable)
	void Multi_RotateTurret(const FVector TargetLocation, const float DeltaTime);
	
	UFUNCTION(Server, Unreliable, BlueprintCallable)
	void Server_RotateTurret(const FVector TargetLocation, const float DeltaTime);
	
	UFUNCTION(BlueprintCallable)
	void RotateTurret(const FVector TargetLocation, const float DeltaTime);
	
	UFUNCTION(BlueprintCallable)
	void RotateTurretToCursor(const float DeltaTime);
	
	UFUNCTION(BlueprintCallable)
	void RotateTurretToPlayer(const float DeltaTime, APawn* Pawn);
	
	UFUNCTION(BlueprintCallable)
	bool IsFacingTarget(const AActor* TargetActor, const float AcceptableAngle) const;
	
	UFUNCTION(Server, Reliable, BlueprintCallable)
	virtual void Server_Fire();
	
	UFUNCTION(BlueprintCallable)
	virtual void Fire();
	
	UPROPERTY(BlueprintAssignable)
	FOnFireSignature OnFire;
	
	UPROPERTY(BlueprintAssignable)
	FOnCurrentAmmoChangedSignature OnCurrentAmmoChanged;

protected:
	virtual void BeginPlay() override;
	virtual void OnRep_PlayerState() override;
	
	UFUNCTION()
	void OnRep_BurstCounter(int32 OldValue);
	
	UFUNCTION()
	void OnRep_CurrentAmmo(int32 OldValue);
	
	UFUNCTION()
	void OnDeathFinishedEvent(const UHealthComponent* HealthComp, AActor* ComponentOwner);
	
	UFUNCTION()
	TArray<FName> GetMaterialSlotOptions() const;
	
	UFUNCTION()
	TArray<FName> GetMaterialParameterNames() const;
	
	UFUNCTION(BlueprintCallable)
	float GetInterpAlpha(float Duration, const float ElapsedTime, bool bSmooth = false);
	
	UFUNCTION(BlueprintCallable)
	int32 GetCurrentAmmo() const { return CurrentAmmo; }
	
	UFUNCTION(BlueprintCallable)
	int32 GetMaxAmmoCount() const { return MaxAmmoCount; }
	
	UFUNCTION()
	void OnTeamChangedEvent(int32 TeamId);
	
	UFUNCTION(BlueprintCallable)
	void SetTeamColor(int32 Id);
	
	// ================================================
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	TObjectPtr<UCapsuleComponent> Capsule = nullptr;
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> BaseMesh = nullptr;
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> TurretMesh = nullptr;
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	TObjectPtr<USceneComponent> ProjectileSpawnPoint = nullptr;
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	TObjectPtr<UHealthComponent> HealthComponent = nullptr;
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<AProjectile> ProjectileClass = nullptr;
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, meta = (GetOptions = "GetMaterialSlotOptions"))
	FName MaterialSlotName = NAME_None;
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, meta = (GetOptions = "GetMaterialParameterNames"))
	FName MaterialParameterName = NAME_None;
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	FLinearColor TeamColor = FLinearColor(1.0f, 1.0f, 1.0f);
	
	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<UMaterialInstanceDynamic> TeamMaterialDynamic = nullptr;
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	float TurretRotationSpeed = 5.0f;
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	bool bDrawDebug = false;
	
private:
	void SetupTurretPawn();
	
	UFUNCTION()
	void SetupPawnTeam();
	
	UFUNCTION()
	void SpawnProjectile();
		
	UPROPERTY(ReplicatedUsing = OnRep_BurstCounter)
	int32 BurstCounter = 0;
	
	UPROPERTY(ReplicatedUsing = OnRep_CurrentAmmo)
	int32 CurrentAmmo = 0;
	
	UPROPERTY()
	int32 MaxAmmoCount = 7;
	
	
};
