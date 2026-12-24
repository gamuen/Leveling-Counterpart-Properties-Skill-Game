// Fill out your copyright notice in the Description page of Project Settings.


#include "Monster.h"
#include "MonsterAI.h"
#include "PlayerCharacter.h"

#include <cmath>
#include "GameFramework/CharacterMovementComponent.h"

#include "Blueprint/UserWidget.h"
#include "EnhancedInputSubSystems.h"
#include "EnhancedInputComponent.h"
#include "Components/WidgetComponent.h"
#include "Kismet/GameplayStatics.h"

#include "MonsterStatusWidget.h"
#include "Components/CapsuleComponent.h"

// Sets default values
AMonster::AMonster()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	ai = CreateDefaultSubobject<UMonsterAI>(TEXT("AI"));

	SetActorScale3D(FVector(Size, Size, Size));


	// 몬스터 상태 UI 컴포넌트 생성
	MonsterStatusComponent =
		CreateDefaultSubobject<UWidgetComponent>(
			TEXT("MonsterStatusComponent")
		);

	// 몬스터의 캡슐 컴포넌트에 부착
	MonsterStatusComponent->SetupAttachment(
		GetCapsuleComponent()
	);

	// 몬스터 머리 위 위치 설정
	MonsterStatusComponent->SetRelativeLocation(
		FVector(0.0f, 0.0f, 130.0f)
	);

	// 화면을 향하도록 설정
	MonsterStatusComponent->SetWidgetSpace(
		EWidgetSpace::Screen
	);

	// 위젯 크기 설정
	MonsterStatusComponent->SetDrawSize(
		FVector2D(240.0f, 100.0f)
	);

	// 위젯의 하단 중앙을 위치 기준으로 설정
	MonsterStatusComponent->SetPivot(
		FVector2D(0.5f, 1.0f)
	);

	// 충돌 비활성화
	MonsterStatusComponent->SetCollisionEnabled(
		ECollisionEnabled::NoCollision
	);

	if (!IsAttacked) {
		MonsterStatusComponent->SetVisibility(false);
	}

}

// Called when the game starts or when spawned
void AMonster::BeginPlay()
{
	Super::BeginPlay();

	hp = hp*pow(1.02, Level - 1);
	MaxHP = MaxHP*pow(1.02, Level - 1);

	Close_Atk = Close_Atk*(pow(1.02, Level - 1));
	Slash_Atk = Slash_Atk*(pow(1.02, Level - 1));
	Cut_Atk = Cut_Atk*(pow(1.02, Level - 1));
	Rotation_Pen = Rotation_Pen*(pow(1.02, Level - 1));

	Rock_Armor = Rock_Armor*(pow(1.02, Level - 1));
	Thin_Fiber = Thin_Fiber*(pow(1.02, Level - 1));
	Thick_Fiber = Thick_Fiber*(pow(1.02, Level - 1));
	Organic_Armor = Organic_Armor*(pow(1.02, Level - 1));

	Straight_Atk = Straight_Atk*(pow(1.02, Level - 1));

	GivingExp = 100 * pow(1.02, Level - 1);

	GetCharacterMovement()->MaxWalkSpeed = MoveSpeed;

	auto actor = UGameplayStatics::GetActorOfClass(GetWorld(), APlayerCharacter::StaticClass());
	player = Cast<APlayerCharacter>(actor);

	InitializeMonsterStatusUI();
	
}

// Called every frame
void AMonster::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AMonster::InitializeMonsterStatusUI()
{
	if (GetNetMode() == NM_DedicatedServer)
	{
		return;
	}

	if (!IsValid(MonsterStatusComponent))
	{
		return;
	}

	// WidgetComponent 내부의 Widget 초기화
	MonsterStatusComponent->InitWidget();

	// 실제 생성된 위젯 객체 가져오기
	MonsterStatusWidget =
		Cast<UMonsterStatusWidget>(
			MonsterStatusComponent->GetUserWidgetObject()
		);

	if (!IsValid(MonsterStatusWidget))
	{
		UE_LOG(
			LogTemp,
			Warning,
			TEXT("MonsterStatusWidget is Invalid")
		);

		return;
	}

	// 최초 스탯 전달
	UpdateMonsterStatusUI(0);
}

void AMonster::SetMonsterSize() {

	SetActorScale3D(FVector(Size, Size, Size));

}

void AMonster::UpdateMonsterStatusUI(float Damage)
{
	if (!IsAttacked) {
	
		HideMonsterStatusUI();
		return;
	}

	if (!IsValid(MonsterStatusComponent))
	{
		return;
	}

	if (!IsValid(MonsterStatusWidget))
	{
		MonsterStatusWidget =
			Cast<UMonsterStatusWidget>(
				MonsterStatusComponent
				->GetUserWidgetObject()
			);
	}

	if (!IsValid(MonsterStatusWidget))
	{
		return;
	}

	// 사망한 몬스터의 UI 숨김
	if (hp <= 0.0f)
	{
		HideMonsterStatusUI();

		return;
	}

	// 몬스터의 현재 스탯 전달
	MonsterStatusWidget->UpdateStats(
		Level,
		hp,
		MaxHP,
		Close_Atk,
		Damage
	);
}

void AMonster::HideMonsterStatusUI()
{
	if (IsValid(MonsterStatusComponent))
	{
		MonsterStatusComponent->SetVisibility(false);
	}
}

void AMonster::ApplyMonsterDamage(float DamageValue)
{
	MonsterStatusComponent->SetVisibility(true);

	IsAttacked = true; 

	// 멀티플레이에서는 서버에서만 체력 변경
	if (!HasAuthority())
	{
		return;
	}

	if (DamageValue <= 0.0f || hp <= 0.0f)
	{
		return;
	}

	// 실제 몬스터 체력 감소
	hp = FMath::Clamp(
		hp - DamageValue,
		0.0f,
		MaxHP
	);

	// 체력 변경 즉시 UI 갱신
	UpdateMonsterStatusUI(DamageValue);
}

void AMonster::SetMySpawnPoint(AActor* spawnPoint)
{
	MySpawnPoint = spawnPoint;
}

void AMonster::SetMonsterLevel(float newLevel)
{
	Level = newLevel;

	ai->Level = newLevel;
}

// Called to bind functionality to input
void AMonster::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AMonster::InitializeMonster(float newLevel) {

	hp = hp * pow(1.02, newLevel - 1);
	MaxHP = MaxHP * pow(1.02, newLevel - 1);

	Close_Atk = Close_Atk * (pow(1.02, newLevel - 1));
	Slash_Atk = Slash_Atk * (pow(1.02, newLevel - 1));
	Cut_Atk = Cut_Atk * (pow(1.02, newLevel - 1));
	Rotation_Pen = Rotation_Pen * (pow(1.02, newLevel - 1));

	Rock_Armor = Rock_Armor * (pow(1.02, newLevel - 1));
	Thin_Fiber = Thin_Fiber * (pow(1.02, newLevel - 1));
	Thick_Fiber = Thick_Fiber * (pow(1.02, newLevel - 1));
	Organic_Armor = Organic_Armor * (pow(1.02, newLevel - 1));

	Straight_Atk = Straight_Atk * (pow(1.02, newLevel - 1));

	GivingExp = 100 * pow(1.02, newLevel - 1);

	ai->CurrentHP = hp;
	ai->MaxHP = MaxHP;
	ai->Close_Atk = Close_Atk;
	ai->Slash_Atk = Slash_Atk;

	ai->Cut_Atk = Cut_Atk;
	ai->Rotation_Pen = Rotation_Pen;
	ai->Rock_Armor = Rock_Armor;

	ai->Thin_Fiber = Thin_Fiber;
	ai->Thick_Fiber = Thick_Fiber;
	ai->Organic_Armor = Organic_Armor;

	ai->GivingExp = GivingExp;

}


float AMonster::GetMaxHP() {

	return MaxHP;

};

float AMonster::GetCurrentHP() {

	return hp;
};

float AMonster::GetMonsterLevel() {

	return Level;
};

float AMonster::GetClose_Atk() {

	return Close_Atk;
};

float AMonster::GetRock_Armor() {

	return Rock_Armor;
};

float AMonster::GetSlash_Atk() {

	return Slash_Atk;
};

float AMonster::GetThin_Fiber() {

	return Thin_Fiber;
};

float AMonster::GetCut_Atk() {

	return Cut_Atk;
};

float AMonster::GetThick_Fiber() {

	return Thick_Fiber;
};

float AMonster::GetRotation_Pen() {

	return Rotation_Pen;
};

float AMonster::GetOrganic_Armor() {

	return Organic_Armor;
};

float AMonster::GetStraight_Atk() {

	return Straight_Atk;
};

float AMonster::GetGivingExp() {

	return GivingExp;
};