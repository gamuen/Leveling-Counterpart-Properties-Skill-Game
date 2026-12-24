// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MonsterRampageSpawnManager.generated.h"

UCLASS()
class BEAUTIFUL_MOUNTAIN_API AMonsterRampageSpawnManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMonsterRampageSpawnManager();

	UPROPERTY(EditAnywhere, Category= "Property")
	float minSpawnTime = 0;
	UPROPERTY(EditAnywhere, Category = "Property")
	float maxSpawnTime = 4;

	// 스폰 포인트별 최대 몬스터 수
	UPROPERTY(EditAnywhere, Category = "MonsterSpawn")
	int32 maxMonsterPerSpawnPoint = 24;

	// 스폰 포인트별 현재 몬스터 수
	UPROPERTY(EditAnywhere, Category = "Property")
	TMap<AActor*, int32> spawnPointMonsterCount;

	UPROPERTY(EditAnywhere, Category = "Property")
	TArray<class AActor*> monsterSpawnPoints;

	UPROPERTY(EditAnywhere, Category = "Property")
	TArray<TSubclassOf<class AMonster>> monsterCollection; 

	FTimerHandle timerHandle;

	void SpawnMonster();

	void DecreaseSpawnCount(AActor* spawnPoint);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
