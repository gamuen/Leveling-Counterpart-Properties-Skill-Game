// Fill out your copyright notice in the Description page of Project Settings.


#include "Arrow.h"

#include "Components/SphereComponent.h"
#include "MonsterAI.h"
#include "PlayerCharacter.h"

#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Particles/ParticleSystemComponent.h"

// Sets default values
AArrow::AArrow()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	collisionComp = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionComp"));
	collisionComp->SetSphereRadius(0.9);

	RootComponent = collisionComp;
	ArrowMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ArrowMeshComp"));

	ArrowMeshComp->SetupAttachment(collisionComp);
	ConstructorHelpers::FObjectFinder<UStaticMesh> TempGunMesh(TEXT("/Game/FreeMeleeWeaps/Static_Meshes/Blueish_Arrow"));

	if (TempGunMesh.Succeeded()) {

		// grenadeMeshcomp 에 grenade mesh 에 해당하는 object mesh 를 tempgun staticmesh 로 생성하고 해당 메쉬 기준 상대적 위치 값과 상대적 회전량 값 설정하기.  
		ArrowMeshComp->SetStaticMesh(TempGunMesh.Object);
		ArrowMeshComp->SetRelativeLocation(FVector(0, 0, 0));

		ArrowMeshComp->SetRelativeRotation(FRotator(0, 0, 0));
		ArrowMeshComp->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);

		// Projectile 객체를 생성해 충돌 객체의 초기 속도와 최대 속도를 설정하고 bounciness 를 0.3 으로 맞춰 movementComp 에 부착하기. 
		movementComp = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("MovementComp"));
		movementComp->SetUpdatedComponent(collisionComp);

		movementComp->InitialSpeed = 12000;
		movementComp->MaxSpeed = 16000;

		movementComp->bShouldBounce = true;
		movementComp->Bounciness = 0.1;
		movementComp->ProjectileGravityScale = 0.05f;
	}

	ConstructorHelpers::FObjectFinder<USoundBase> tempSound(TEXT("/Game/ImpactSounds/ImpactWav/Bones_Blood_Impact_09"));
	if (tempSound.Succeeded()) {

		ShotSound = tempSound.Object;
	}

}

// Called when the game starts or when spawned
void AArrow::BeginPlay()
{
	Super::BeginPlay();

	collisionComp->OnComponentBeginOverlap.AddDynamic(this, &AArrow::OnArrowOverlap);

	FTimerHandle vanishTimer;
	GetWorld()->GetTimerManager().SetTimer(vanishTimer, FTimerDelegate::CreateLambda(
		[this]()->void {
			Vanish();
		}
	), 9.8, false);

	if (tailEffect) {

		UParticleSystemComponent* ParticleComponent = UGameplayStatics::SpawnEmitterAttached(
			tailEffect, ArrowMeshComp, TEXT("TailSocket"), FVector(0), FRotator(0), EAttachLocation::SnapToTarget, false
		);

		ParticleComponent->SetRelativeScale3D(FVector(1.7f));
		ParticleComponent->Activate();
	}
	
}

// Called every frame
void AArrow::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AArrow::Vanish() {

	Destroy();
}


void AArrow::OnArrowOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult) {

	if (!OtherActor || OtherActor == this)
		return;

	// 다른 저격탄알과의 충돌이 일어나는 경우에는 서로 충돌 반응을 일으키지 않도록 return 합니다. 
	if (Cast<AArrow>(OtherActor))
		return;

	if (OtherActor) {
		FTransform impactTrans;
		impactTrans.SetLocation(SweepResult.ImpactPoint);

		APlayerCharacter* player = Cast<APlayerCharacter>(GetInstigator());

		UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), impactEffect, impactTrans);
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), ShotSound, SweepResult.ImpactPoint);

		// 몬스터/ 다른 플레이어 액터에 맞았을 경우의 처리 구문을 아래에 작성하시면 됩니다.
		UObject* MonsterObject = SweepResult.GetActor()->GetDefaultSubobjectByName(TEXT("AI"));

		if (MonsterObject)
		{
			UMonsterAI* MonsterAI = Cast<UMonsterAI>(MonsterObject);

			if (MonsterAI)
			{
				if (player->CurrentPlayerWeapon == WeaponType::Bow)
				{
					// 데미지 계산
					const float Damage1 =
						FMath::Pow(player->Straight_Atk, 1.3f) * 0.3 /
						MonsterAI->Rock_Armor;

					const float Damage2 =
						FMath::Pow(player->Straight_Atk, 1.8f) * 0.5 /
						MonsterAI->Thin_Fiber;

					const float Damage3 =
						FMath::Pow(player->Straight_Atk, 1.6f) * 0.2 /
						MonsterAI->Thick_Fiber;

					const float Damage4 =
						FMath::Pow(player->Straight_Atk, 2.0f) * 3 /
						MonsterAI->Organic_Armor;

					const float Damage = Damage1 * 0.25 + Damage2 * 0.25 + Damage3 * 0.25 + Damage4 * 0.25;

					// 몬스터에게 피해 적용
					MonsterAI->OnMonsterDamage(Damage);
				}
			}
		}

		Vanish();
	}

}


void AArrow::SetVelocity(FVector startPos, FVector targetpos) {

	FVector direction = targetpos - startPos;

	direction.Normalize();
	movementComp->Velocity = direction * movementComp->InitialSpeed;

}

