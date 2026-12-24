// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Monster.generated.h"

class UWidgetComponent;
class UMonsterStatusWidget;

UCLASS()
class BEAUTIFUL_MOUNTAIN_API AMonster : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AMonster();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// 몬스터 UI 초기화
	void InitializeMonsterStatusUI();

	// 몬스터 스탯 UI 갱신
	void UpdateMonsterStatusUI(float Damage);

	// 몬스터 UI 숨기기
	void HideMonsterStatusUI();

	void SetMonsterSize();

	// 몬스터 체력 감소
	void ApplyMonsterDamage(float DamageValue);

	// 몬스터 머리 위 UI 컴포넌트
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<UWidgetComponent> MonsterStatusComponent;

	// 실제 위젯 객체
	UPROPERTY(Transient)
	TObjectPtr<UMonsterStatusWidget> MonsterStatusWidget;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AIComponent")
	class UMonsterAI* ai;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	bool IsAttacked = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "HPBar")
	class UWidgetComponent* HPWidgetComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Monster|Size")
	float Size = 1.0f;

	UPROPERTY()
	class APlayerCharacter* player;

	// Name_Of_Creature, its now on SpawnPoint.

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Monster Stat")
	FString Name = "Giant_Golem";

	UPROPERTY()
	AActor* MySpawnPoint = nullptr;

	void SetMySpawnPoint(AActor* spawnPoint);

	void InitializeMonster(float newLevel);

	AActor* GetMySpawnPoint() const
	{
		return MySpawnPoint;
	}

	// stats of every Creature

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Monster Stat")
	float MaxHP = 100;

	UFUNCTION()
	float GetMaxHP();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Monster Stat")
	float hp = 100;

	UFUNCTION()
	float GetCurrentHP();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Monster Stat")
	float Level=1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Monster Stat")
	FString ArmorType;

	UFUNCTION()
	float GetMonsterLevel();

	void SetMonsterLevel(float newLevel);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Close_Atk = 13;

	UFUNCTION()
	float GetClose_Atk();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Rock_Armor = 13;

	UFUNCTION()
	float GetRock_Armor();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Slash_Atk = 13;

	UFUNCTION()
	float GetSlash_Atk();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Thin_Fiber = 13;

	UFUNCTION()
	float GetThin_Fiber();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Cut_Atk = 13;

	UFUNCTION()
	float GetCut_Atk();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Thick_Fiber = 13;

	UFUNCTION()
	float GetThick_Fiber();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Rotation_Pen = 13;

	UFUNCTION()
	float GetRotation_Pen();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Organic_Armor = 13;

	UFUNCTION()
	float GetOrganic_Armor();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Straight_Atk = 13;

	UFUNCTION()
	float GetStraight_Atk();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Monster Stat")
	float GivingExp = 100;

	UFUNCTION()
	float GetGivingExp();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Monster|Movement")
	float MoveSpeed = 1000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Monster|Movement")
	float attackRange = 250.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Monster|Movement")
	float detectRange = 8000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HPBar")
	float HPBarVisibleDistance = 10000.0f;

};
