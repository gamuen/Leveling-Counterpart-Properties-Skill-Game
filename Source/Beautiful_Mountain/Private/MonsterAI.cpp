// Fill out your copyright notice in the Description page of Project Settings.


#include "MonsterAI.h"
#include "MonsterAnim.h"
#include "Monster.h"
#include "MonsterRampageSpawnManager.h"
#include "Sound/SoundBase.h"

#include "Kismet/GameplayStatics.h"
#include "Components/CapsuleComponent.h"
#include "PlayerCharacter.h"

#include "AIController.h"
#include "NavigationSystem.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Navigation/PathFollowingComponent.h"
#include <cmath>

// Sets default values for this component's properties
UMonsterAI::UMonsterAI()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UMonsterAI::BeginPlay()
{
	Super::BeginPlay();

	auto actor = UGameplayStatics::GetActorOfClass(GetWorld(), APlayerCharacter::StaticClass());

	player = Cast<APlayerCharacter>(actor);

	monster = Cast<AMonster>(GetOwner());

	anim = Cast<UMonsterAnim>(monster->GetMesh()->GetAnimInstance());

	monster->SpawnDefaultController();

	aiControl = Cast<AAIController>(monster->GetController());

	Level = monster->GetMonsterLevel();
	CurrentHP = monster->GetCurrentHP();
	MaxHP = monster->GetMaxHP();

	Close_Atk = monster->GetClose_Atk();
	Slash_Atk = monster->GetSlash_Atk();
	Cut_Atk = monster->GetCut_Atk();
	Rotation_Pen = monster->GetRotation_Pen();

	Rock_Armor = monster->GetRock_Armor();
	Thin_Fiber = monster->GetThin_Fiber();
	Thick_Fiber = monster->GetThick_Fiber();
	Organic_Armor = monster->GetOrganic_Armor();

	Straight_Atk = monster->GetStraight_Atk();

	GivingExp = monster->GetGivingExp();
	
}


// Called every frame
void UMonsterAI::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (aiState == MonsterState::IdleState) {

		IdleState();

	}
	else if (aiState == MonsterState::MoveState) {

		MoveState();

	}
	else if (aiState == MonsterState::AttackState) {

		AttackState();

	}
	else if (aiState == MonsterState::DamageState) {

		DamageState();

	}
	else if (aiState == MonsterState::DeathState) {

		DeathState();

	}
}

void UMonsterAI::IdleState() {

	currentTime += GetWorld()->DeltaTimeSeconds;

	if (currentTime > idleCoolTime) {

		aiState = MonsterState::MoveState;

		currentTime = 0;

		anim->aiState = aiState;

		GetRandomLocation(monster->GetActorLocation(), 1500, randLocation);

	}

}

bool UMonsterAI::GetRandomLocation(FVector currentLocation, float range, FVector& location) {

	UNavigationSystemV1* p = UNavigationSystemV1::GetNavigationSystem(GetWorld());

	FNavLocation nvloc;

	bool result = p->GetRandomReachablePointInRadius(currentLocation, range, nvloc);

	location = nvloc.Location;

	return result;

}

bool UMonsterAI::CreateNaviPath(FVector curLocation, FVector destLocation) {

	// player 액터와 몬스터간의 방향 벡터를 참고하여 경로 설정이 되면, aiControl 이 ABuildPathFindingQuey 를 통해 FAIMoveRequest 의 req 객체를 활용하여
	// 목적지 위치까지의 자동 경로 탐색을 실행합니다.
	/// "AI야, 이 위치까지 이동해. 도착했다고 판단하는 거리는 10cm로 해." : FAIMoveRequest는 AI에게 "어디로 이동해라"라는 이동 명령의 내용을 담는 객체입니다.

	FVector dir = destLocation - curLocation;

	UNavigationSystemV1* pns = UNavigationSystemV1::GetNavigationSystem(GetWorld());

	FPathFindingQuery query;

	FAIMoveRequest req;

	req.SetAcceptanceRadius(10);
	req.SetGoalLocation(destLocation);

	aiControl->BuildPathfindingQuery(req, query);
	// FAIMoveRequest에 들어 있는 이동 요구사항을 실제 네비게이션 경로 탐색에 사용할 FPathFindingQuery로 변환해서 query에 넣는다는 의미입니다. 

	FPathFindingResult r = pns->FindPathSync(query);

	return r.IsSuccessful();

}

void UMonsterAI::MoveState() {

	FVector dir = player->GetActorLocation() - monster->GetActorLocation();

	bool bCanMove = CreateNaviPath(
		monster->GetActorLocation(),
		player->GetActorLocation()
	);

	// 플레이어가 감지 범위 안에 있는 경우
	if (dir.Size() <= detectRange)
	{
		// 플레이어에게 이동할 수 있는 경로가 존재하는지 확인
		if (CreateNaviPath(monster->GetActorLocation(), player->GetActorLocation()))
		{
			aiControl->MoveToLocation(player->GetActorLocation());
		}
		else
		{
			// 플레이어에게 경로상으로 갈 수 없다면 반경 50m 이내의 랜덤 위치로 이동합니다. 
			auto result = aiControl->MoveToLocation(randLocation);

			if (result == EPathFollowingRequestResult::AlreadyAtGoal)
			{
				GetRandomLocation(
					monster->GetActorLocation(),
					3000,
					randLocation
				);
			}
		}
	}
	else
	{
		// 플레이어가 감지 범위 밖이라서 감지 자체가 안 된다면, 역시 50m 이내에서 랜덤 이동을 합니다. 
		auto result = aiControl->MoveToLocation(randLocation);

		if (result == EPathFollowingRequestResult::AlreadyAtGoal)
		{
			GetRandomLocation(
				monster->GetActorLocation(),
				3000,
				randLocation
			);
		}
	}

	if (dir.Size() < monster->attackRange) {

		aiControl->StopMovement();

		aiState = MonsterState::AttackState;

		anim->aiState = aiState;

		anim->isAttack = true;

		currentTime = attackCoolTime;

		AActor* OwnerActor = GetOwner();

		if (IsValid(OwnerActor) && MonsterAttackSound)
		{
			UGameplayStatics::PlaySoundAtLocation(
				this,
				MonsterAttackSound,
				OwnerActor->GetActorLocation()
			);
		}
	}

}

void UMonsterAI::AttackState() {

	currentTime += GetWorld()->DeltaTimeSeconds;

	if (currentTime > attackCoolTime) {

		currentTime = 0;
		anim->isAttack = true;

	}
	// UpdateRotation 함수는 먼저 타겟 액터의 방향으로 회전하게 만드는 함수입니다. 회전 후, 해당 플레이어 액터와의 거리를 측정한 후 
	// 해당 거리가 attackRange 보다 크면 moveState 로 전환한 후, 해당 플레이어 위치로 공격 대신 추적하게 합니다. 

	UpdateRotation(GetWorld()->DeltaTimeSeconds);

	float distance = FVector::Distance(player->GetActorLocation(), monster->GetActorLocation());
	if (distance > monster->attackRange) {

		aiState = MonsterState::MoveState;

		anim->aiState = aiState;

		GetRandomLocation(monster->GetActorLocation(), 1000, randLocation);

	}

}

void UMonsterAI::DamageState() {

	currentTime += GetWorld()->DeltaTimeSeconds;

	if (currentTime > stunCoolTime) {

		aiState = MonsterState::IdleState;

		currentTime = 0;

		anim->aiState = aiState;

	}

}

void UMonsterAI::OnMonsterDamage(float damageVal) {

	CurrentHP -= damageVal;

	AActor* OwnerActor = GetOwner();

	monster->ApplyMonsterDamage(damageVal);

	// 기존 AI 코드와의 호환을 위한 체력 동기화
	CurrentHP = monster->hp;

	if (IsValid(OwnerActor) && MonsterHitSound)
	{
		UGameplayStatics::PlaySoundAtLocation(
			this,
			MonsterHitSound,
			OwnerActor->GetActorLocation()
		);
	}

	FString HPString = FString::SanitizeFloat(CurrentHP);

	if (CurrentHP > 0) {

		aiState = MonsterState::DamageState;

		int32 idx = FMath::RandRange(0, 1);

		FString sectionName = FString::Printf(TEXT("HitReact%d"), idx);

		anim->PlayDamageMontage(FName(*sectionName));


	}
	else {

		monster->hp = 0;
		monster->GivingExp = 0;

		if (aiState != MonsterState::DeathState) {

			if (bIsDeathProcessed)
			{
				return;
			}

			bIsDeathProcessed = true;

			monster->HideMonsterStatusUI();

			aiState = MonsterState::DeathState;

			player->CurrentHP += 8 * pow(1.02, Level - 1);

			if (player->CurrentHP > player->MaxHP) {
			
				player->CurrentHP = player->MaxHP;

			}

			player->CurrentExp += GivingExp;

			player->UpdatePlayerStatusUI();

			player->LevelUp();

			monster->GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

			anim->PlayDeathMontage(TEXT("DeathStart"));

			AActor* spawnPoint = monster->GetMySpawnPoint();

			if (IsValid(spawnPoint))
			{
				if (AMonsterRampageSpawnManager* Manager =
					Cast<AMonsterRampageSpawnManager>(
						UGameplayStatics::GetActorOfClass(
							GetWorld(),
							AMonsterRampageSpawnManager::StaticClass()
						)
					))
				{
					Manager->DecreaseSpawnCount(spawnPoint);
				}
			}

			// 3초 후 몬스터 Destroy
			GetWorld()->GetTimerManager().SetTimer(
				DeathTimerHandle,
				[this]()
				{
					if (monster)
					{
						monster->Destroy();
					}
				},
				3.0f,
				false
			);

		}

	}

	anim->aiState = aiState;
}

void UMonsterAI::DeathState() {

	if (anim->isDeath == false) {

		return;

	}

	FVector p0 = monster->GetActorLocation();

	// 가라앉는 속도를 초당 50cm 로 결정합니다. 
	FVector vt = FVector::DownVector * 50.0f * GetWorld()->DeltaTimeSeconds;

	FVector p = p0 + vt;

	monster->SetActorLocation(p);
}

void UMonsterAI::UpdateRotation(float DeltaTime) {

	FVector DirectionToTarget = (player->GetActorLocation() - monster->GetActorLocation()).GetSafeNormal();

	FRotator TargetRotation = DirectionToTarget.Rotation();

	FRotator CurrentRotation = aiControl->GetControlRotation();

	float RotationSpeed = 10.0f;

	FRotator NewRotation = FMath::RInterpTo(CurrentRotation, TargetRotation, DeltaTime, RotationSpeed);

	monster->SetActorRotation(NewRotation);

}

