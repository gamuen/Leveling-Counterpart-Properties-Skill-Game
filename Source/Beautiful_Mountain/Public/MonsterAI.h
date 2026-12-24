// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MonsterAI.generated.h"

UENUM(BlueprintType)
enum class MonsterState :uint8
{
	IdleState,
	MoveState,
	AttackState,
	DamageState,
	DeathState,

};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class BEAUTIFUL_MOUNTAIN_API UMonsterAI : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UMonsterAI();

	// 몬스터의 ai 컨트롤러 변수, 몬스터 자신의 객체, 애님 객체, 몬스터가 공격할 경우 또는 몬스터가 공격을 받을 경우를 포함해 호출할 플레이어 객체 변수를 정의합니다. 
	UPROPERTY()
	class AAIController* aiControl;

	UPROPERTY()
	class AMonster* monster;

	UPROPERTY()
	class UMonsterAnim* anim;
	bool bIsDeathProcessed = false;

	UPROPERTY()
	class APlayerCharacter* player;

	void OnMonsterDamage(float damageVal);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* MonsterHitSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* MonsterAttackSound;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	

	// MonsterAI 특징 중 몬스터의 휴식 타임, 몬스터의 공격 범위, 스턴이 걸렸을 때 idle 상태로 돌아가는 시간변수, 몬스터를 처치했을 때 처치한 플레이어에게 지급하는 경험치 변수,
	// 몬스터가 플레이어를 탐지할 수 있는 반경을 변수로 정의합니다. 

	UPROPERTY(EditDefaultsOnly, Category = "AI")
	float idleCoolTime = 1;

	UPROPERTY(EditAnywhere, Category = "AI")
	float attackRange = 250.0f;

	UPROPERTY(EditAnywhere, Category = "AI")
	float stunCoolTime = 1.0f;

	UPROPERTY(EditAnywhere, Category = "AI")
	float attackCoolTime = 2.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float CurrentHP = 100;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float MaxHP = 100;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Level=1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Close_Atk = 13;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Rock_Armor = 13;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Slash_Atk = 13;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Thin_Fiber = 13;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Cut_Atk = 13;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Thick_Fiber = 13;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Rotation_Pen = 13;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Organic_Armor = 13;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Straight_Atk = 13;

	UPROPERTY()
	float GivingExp = 100;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float detectRange = 8000.0f;

	float currentTime = 1.0f;

	// 몬스터의 돌아다닐 목적 위치를 랜덤 위치로써 생성하는 함수와 변수를 선언합니다.

	bool GetRandomLocation(FVector currentLocation, float range, FVector& location);

	FVector randLocation;

	// 몬스터가 향하고자 하는 목적지가 다른 지점으로 변경될 때마다 자연스럽게 턴하게 회전자를 부드럽게 조정해 주는 함수와
	// 매번 할당되는 새 목적지로 가기 위한 최적의 경로를 탐색해 주는 함수를 선언합니다. 

	void UpdateRotation(float DeltaTime);

	bool CreateNaviPath(FVector curLocation, FVector destLocation);


	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	MonsterState aiState = MonsterState::IdleState;

	UPROPERTY()
	FTimerHandle DeathTimerHandle;

	// 몬스터의 각 상태에서 어떤 행동을 취해야 하는지를 정의해주는 함수들을 선언한 후, TickComponent 를 통해 매 프레임마다 몬스터의 상태를 체크하여 
	// 상태별로 실행해야 하는 애니메이션과 실행 효과들을 각 상황 함수 별로 할당해 주는 함수를 선언합니다. 

	void IdleState();

	void MoveState();

	void AttackState();

	void DamageState();

	void DeathState();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
