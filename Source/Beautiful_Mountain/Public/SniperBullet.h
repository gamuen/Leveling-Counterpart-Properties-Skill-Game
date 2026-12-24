// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SniperBullet.generated.h"

UCLASS()
class BEAUTIFUL_MOUNTAIN_API ASniperBullet : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ASniperBullet();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, Category = "Movement")
	class UProjectileMovementComponent* movementComp;

	UPROPERTY(VisibleAnywhere, Category = "Collision")
	class USphereComponent* collisionComp;

	UPROPERTY(VisibleAnywhere, Category = "BodyMesh")
	class UStaticMeshComponent* SniperMeshComp;

	UPROPERTY(EditAnywhere, Category = "SniperEffect")
	class UParticleSystem* tailEffect;

	UPROPERTY(EditAnywhere, Category = "SniperEffect")
	class UParticleSystem* impactEffect;

	UPROPERTY(EditDefaultsOnly, Category=Sound)
	class USoundBase* bomSound;

	void Vanish();

	UFUNCTION()
	void OnSniperOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

	void SetVelocity(FVector startPos, FVector targetpos);

};
