// Fill out your copyright notice in the Description page of Project Settings.

#include "PlayerCharacter.h"

#include "GameFrameWork/SpringArmComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Particles/ParticleSystem.h"
#include "Sound/SoundBase.h"
#include "Arrow.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "TimerManager.h"
#include "PlayerAnimInstance.h"

#include "EnhancedInputSubSystems.h"
#include "EnhancedInputComponent.h"

#include "PlayerStatusWidget.h"
#include "GameFramework/PlayerController.h"
#include "InputActionValue.h"

#include "GameFramework/Actor.h"
#include "Blueprint/UserWidget.h"
#include "Engine/LocalPlayer.h"

#include "Engine/Engine.h"
#include "Particles/ParticleSystemComponent.h"
#include "Components/AudioComponent.h"
#include "Components/WidgetComponent.h"

#include "NiagaraSystem.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "SniperBullet.h"
#include "MonsterAI.h"

#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include <cmath>

// Sets default values
APlayerCharacter::APlayerCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	bUseControllerRotationYaw = true;

	// 플레이어에게 장착할 스켈레탈 메쉬를 경로명으로써 지정해 줍니다. 이는 메쉬 컴포넌트가 아니라, 스켈레톤 메쉬 컴포넌트입니다. 

	ConstructorHelpers::FObjectFinder<USkeletalMesh> tempMesh(
		TEXT("/Game/AnimStarterPack/UE4_Mannequin/Mesh/SK_Mannequin")
	);

	if (tempMesh.Succeeded()) {
		GetMesh()->SetSkeletalMesh(tempMesh.Object);
		GetMesh()->SetRelativeLocationAndRotation(FVector(0, 0, -90), FRotator(0, -90, 0));
	}

	if (springArmComponent == nullptr) {

		springArmComponent = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComp"));
		springArmComponent->SetupAttachment(RootComponent);
		// springArm 의 위치를 플레이어 캐릭터 기준으로 설정합니다. 
		springArmComponent->SetRelativeLocation(FVector(0, 40, 70));

		springArmComponent->TargetArmLength = springArmTargetLength;
		springArmComponent->bUsePawnControlRotation = true;

	}
	if (cameraComponent == nullptr) {

		cameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComp"));
		cameraComponent->SetupAttachment(springArmComponent);

		cameraComponent->bUsePawnControlRotation = true;

	}

	// 플레이어의 현재 체력 값을 최대 체력으로 할당해 생성합니다. 

	CurrentHP = MaxHP;


	// 플레이어가 사용할 각 무기 스태틱 메쉬 컴포넌트를 생성해 장착하고 있습니다. 

	DaggerMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DaggerComp"));
	DaggerMeshComp->SetupAttachment(GetMesh(), TEXT("hand_rSocket"));
	ConstructorHelpers::FObjectFinder<UStaticMesh> tempDaggerMesh(TEXT("/Game/FreeMeleeWeaps/Static_Meshes/HighRes_Dagger"));

	if (tempDaggerMesh.Succeeded()) {
		// 소켓 skeletal mesh 와 gun skeletal mesh 를 소켓-오브젝트 관계로써 합치는 순간입니다. 
		DaggerMeshComp->SetStaticMesh(tempDaggerMesh.Object);
		DaggerMeshComp->SetRelativeLocation(FVector(-35, 6, -4));
		DaggerMeshComp->SetRelativeRotation(FRotator(-20, 0, 0));

		// sniper gun mesh 를 충돌이 일어나지 않는 메쉬로 설정합니다. 
		DaggerMeshComp->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
	}


	SwordMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SwordComp"));
	SwordMeshComp->SetupAttachment(GetMesh(), TEXT("hand_rSocket"));
	ConstructorHelpers::FObjectFinder<UStaticMesh> tempSwordMesh(TEXT("/Game/FreeMeleeWeaps/Static_Meshes/SM_Greatsword"));

	if (tempSwordMesh.Succeeded()) {

		// 소켓 skeletal mesh 와 gun skeletal mesh 를 소켓-오브젝트 관계로써 합치는 순간입니다. 

		SwordMeshComp->SetStaticMesh(tempSwordMesh.Object);
		SwordMeshComp->SetRelativeLocation(FVector(-10, 7, -4));
		SwordMeshComp->SetRelativeRotation(FRotator(-20, -180, 10));

		// sniper gun mesh 를 충돌이 일어나지 않는 메쉬로 설정합니다. 
		SwordMeshComp->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
	}


	AxeMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("AxeComp"));
	AxeMeshComp->SetupAttachment(GetMesh(), TEXT("hand_rSocket"));
	ConstructorHelpers::FObjectFinder<UStaticMesh> tempAxeMesh(TEXT("/Game/FreeMeleeWeaps/Static_Meshes/Beautiful3D_Axe"));

	if (tempAxeMesh.Succeeded()) {

		// 소켓 skeletal mesh 와 gun skeletal mesh 를 소켓-오브젝트 관계로써 합치는 순간입니다. 

		AxeMeshComp->SetStaticMesh(tempAxeMesh.Object);
		AxeMeshComp->SetRelativeLocation(FVector(-10, 6, -20));
		AxeMeshComp->SetRelativeRotation(FRotator(-10, 180, 0));

		// sniper gun mesh 를 충돌이 일어나지 않는 메쉬로 설정합니다. 
		AxeMeshComp->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
	}


	BowMeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("BowComp"));
	BowMeshComp->SetupAttachment(GetMesh(), TEXT("hand_rSocket"));

	ConstructorHelpers::FObjectFinder<USkeletalMesh> tempBowMesh(TEXT("/Game/FreeMeleeWeaps/Skeletal_Mesh/SK_Bow"));

	if (tempBowMesh.Succeeded()) {

		// 소켓 skeletal mesh 와 gun skeletal mesh 를 소켓-오브젝트 관계로써 합치는 순간입니다. 

		BowMeshComp->SetSkeletalMesh(tempBowMesh.Object);
		BowMeshComp->SetRelativeLocation(FVector(-10, 7, -4));
		BowMeshComp->SetRelativeRotation(FRotator(-20, -180, 10));

		// sniper gun mesh 를 충돌이 일어나지 않는 메쉬로 설정합니다. 
		BowMeshComp->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
	}


	sniperGunMeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SniperGunComp"));
	sniperGunMeshComp->SetupAttachment(GetMesh(), TEXT("hand_rSocket"));
	ConstructorHelpers::FObjectFinder<USkeletalMesh> tempSniperMesh(TEXT("/Game/FPS_Weapon_Bundle/Weapons/Meshes/AR4/SK_AR4_X"));

	if (tempSniperMesh.Succeeded()) {

		// 소켓 skeletal mesh 와 gun skeletal mesh 를 소켓-오브젝트 관계로써 합치는 순간입니다. 

		sniperGunMeshComp->SetSkeletalMesh(tempSniperMesh.Object);
		sniperGunMeshComp->SetRelativeLocation(FVector(-10, 7, -2));
		sniperGunMeshComp->SetRelativeRotation(FRotator(5, 135, 10));

		// sniper gun mesh 를 충돌이 일어나지 않는 메쉬로 설정합니다. 
		sniperGunMeshComp->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
	}

	// 총구와 화살을 놓고 활시위를 당겨 움직이는 활의 중앙 부분을 컴포넌트로써 생성해 각각 총, 활 스태틱 메쉬의 원하는 위치에 부착해 줍니다. 

	gunMuzzleComp = CreateDefaultSubobject<UNiagaraComponent>(TEXT("gunMuzzleComp"));
	gunMuzzleComp->SetupAttachment(RootComponent);
	gunMuzzleComp->AddRelativeRotation(FRotator(0,-90.0,0));
	gunMuzzleComp->SetAutoActivate(false);

	BowCenterComp = CreateDefaultSubobject<UNiagaraComponent>(
		TEXT("BowCenterComp")
	);
	BowCenterComp->SetupAttachment(
		BowMeshComp,
		FName("BowCenter")
	);
	BowCenterComp->SetRelativeLocation(FVector::ZeroVector);
	BowCenterComp->SetRelativeRotation(FRotator(0, -90.0f, 0));
	BowCenterComp->SetAutoActivate(false);


	// 

	MovementAudioComponent =
		CreateDefaultSubobject<UAudioComponent>(
			TEXT("MovementAudioComponent")
		);
	MovementAudioComponent->SetupAttachment(
		GetRootComponent()
	);
	MovementAudioComponent->bAutoActivate = false;

}

// Called when the game starts or when spawned
void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* PC =
		Cast<APlayerController>(GetController());

	if (!PC)
	{
		return;
	}

	ULocalPlayer* LocalPlayer = PC->GetLocalPlayer();

	if (!LocalPlayer)
	{
		return;
	}

	UEnhancedInputLocalPlayerSubsystem* Subsystem =
		ULocalPlayer::GetSubsystem<
		UEnhancedInputLocalPlayerSubsystem>(LocalPlayer);

	if (Subsystem)
	{
		Subsystem->AddMappingContext(inputMappingContext, 0);
	}

	// 플레이어 경험치 초기화

	CurrentExp = 0;
	MaxExp = 100;
	Level = 1;

	// 플레이어의 레벨 기반 스탯 증가 값.
	HP = 150 *FMath::Pow(1.02f, Level - 1);

	MaxHP = HP;
	CurrentHP = HP;
	isDeath = false;

	CreatePlayerStatusUI();
	
}

// Called every frame
void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 1 프레임 간격 별로 플레이어가 걷고 있는 상태인지를 점검해 맞다면, 잔디를 밟는 소리를 재생합니다. 

	UpdateMovementSound();
}

// Called to bind functionality to input
void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EIC->BindAction(moveAction, ETriggerEvent::Triggered, this, &APlayerCharacter::InputActionMove);
		EIC->BindAction(lookAndTurnAction, ETriggerEvent::Triggered, this, &APlayerCharacter::InputActionLookAndTurn);
		EIC->BindAction(jumpAction, ETriggerEvent::Triggered, this, &APlayerCharacter::InputActionJump);

		EIC->BindAction(AttackAction, ETriggerEvent::Started, this, &APlayerCharacter::InputActionAttack);
		EIC->BindAction(AttackAction, ETriggerEvent::Completed, this, &APlayerCharacter::InputActionAttack);

		EIC->BindAction(DaggerChangeAction, ETriggerEvent::Started, this, &APlayerCharacter::InputActionDagger);
		EIC->BindAction(SwordChangeAction, ETriggerEvent::Started, this, &APlayerCharacter::InputActionSword);
		EIC->BindAction(AxeChangeAction, ETriggerEvent::Started, this, &APlayerCharacter::InputActionAxe);
		EIC->BindAction(BowChangeAction, ETriggerEvent::Started, this, &APlayerCharacter::InputActionBow);
		EIC->BindAction(GunChangeAction, ETriggerEvent::Started, this, &APlayerCharacter::InputActionGun);

		EIC->BindAction(zoomInOutAction, ETriggerEvent::Started, this, &APlayerCharacter::InputActionZoom);
		EIC->BindAction(zoomInOutAction, ETriggerEvent::Completed, this, &APlayerCharacter::InputActionZoom);

		EIC->BindAction(QSkillAction, ETriggerEvent::Started, this, &APlayerCharacter::InputActionQSkill);
		EIC->BindAction(QSkillAction, ETriggerEvent::Completed, this, &APlayerCharacter::InputActionQSkill);
		EIC->BindAction(ESkillAction, ETriggerEvent::Started, this, &APlayerCharacter::InputActionESkill);
		EIC->BindAction(ESkillAction, ETriggerEvent::Completed, this, &APlayerCharacter::InputActionESkill);

		EIC->BindAction(RSkillAction, ETriggerEvent::Started, this, &APlayerCharacter::InputActionRSkill);
		EIC->BindAction(RSkillAction, ETriggerEvent::Completed, this, &APlayerCharacter::InputActionRSkill);
		EIC->BindAction(FSkillAction, ETriggerEvent::Started, this, &APlayerCharacter::InputActionFSkill);
		EIC->BindAction(FSkillAction, ETriggerEvent::Completed, this, &APlayerCharacter::InputActionFSkill);

		EIC->BindAction(EnforceSkillAction, ETriggerEvent::Started, this, &APlayerCharacter::InputActionEnforceSkill);
	}
}

// 인풋 액션으로 인해 실행되는 함수들 중 플레이어의 이동과 turn, jump, zoomInOut 에 활용되는 함수들입니다. 


void APlayerCharacter::InputActionMove(const FInputActionValue& Value) {

	const FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr) {

		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		AddMovementInput(ForwardDirection, MovementVector.Y);

		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}

}

void APlayerCharacter::UpdateMovementSound()
{
	if (!MovementAudioComponent || !MovementSound)
	{
		return;
	}

	// 실제 수평 이동속도 계산
	const float Speed = GetVelocity().Size2D();

	// 지면 위에서 이동 중인지 확인
	const bool bIsMoving =
		Speed > 10.0f &&
		GetCharacterMovement()->IsMovingOnGround();

	if (bIsMoving)
	{
		if (!MovementAudioComponent->IsPlaying())
		{
			MovementAudioComponent->SetSound(
				MovementSound
			);

			MovementAudioComponent->Play();
		}
	}
	else
	{
		if (MovementAudioComponent->IsPlaying())
		{
			MovementAudioComponent->Stop();
		}
	}
}

// 플레이어가 주위를 돌아볼 때와 점프할 때 실행시키는 인풋 액션에 대응되는 함수입니다. 

void APlayerCharacter::InputActionLookAndTurn(const FInputActionValue& Value) {

	const FVector2D lookTurnVector = Value.Get<FVector2D>();

	AddControllerYawInput(lookTurnVector.X);
	AddControllerPitchInput(lookTurnVector.Y);
}

void APlayerCharacter::InputActionJump(const FInputActionValue& Value) {

	if (Value.Get<bool>()) {

		GetCharacterMovement()->JumpZVelocity = MyJumpVelocity;
		Jump();
	}

}

// 플레이어가 무기를 선택하는 키를 누를 때 플레이어의 현재 무기 컴포넌트를 선택해 주는 함수입니다. 

void APlayerCharacter::SelectWeapon(WeaponType Type) {

	switch (Type) {

	case WeaponType::SniperGun:
		TakeSniperGun();
		break;
	case WeaponType::Dagger:
		TakeDagger();
		break;
	case WeaponType::Sword:
		TakeSword();
		break;

	case WeaponType::Axe:
		TakeAxe();
		break;
	case WeaponType::Bow:
		TakeBow();
		break;

	}
}


// 플레이어가 단검, 장검, 도끼, 활 등 각 무기를 고를 때 가시성을 빛내주거나 꺼 주는 함수입니다. 

void APlayerCharacter::TakeDagger() {

	CurrentPlayerWeapon = WeaponType::Dagger;

	DaggerMeshComp->SetVisibility(true);

	sniperGunMeshComp->SetVisibility(false);
	BowMeshComp->SetVisibility(false);
	AxeMeshComp->SetVisibility(false);
	SwordMeshComp->SetVisibility(false);

};
void APlayerCharacter::TakeSword() {

	CurrentPlayerWeapon = WeaponType::Sword;

	SwordMeshComp->SetVisibility(true);

	DaggerMeshComp->SetVisibility(false);
	sniperGunMeshComp->SetVisibility(false);
	BowMeshComp->SetVisibility(false);
	AxeMeshComp->SetVisibility(false);

};
void APlayerCharacter::TakeAxe() {

	CurrentPlayerWeapon = WeaponType::Axe;

	AxeMeshComp->SetVisibility(true);

	sniperGunMeshComp->SetVisibility(false);
	BowMeshComp->SetVisibility(false);
	SwordMeshComp->SetVisibility(false);
	DaggerMeshComp->SetVisibility(false);

};
void APlayerCharacter::TakeBow() {

	CurrentPlayerWeapon = WeaponType::Bow;

	BowMeshComp->SetVisibility(true);

	sniperGunMeshComp->SetVisibility(false);
	AxeMeshComp->SetVisibility(false);
	SwordMeshComp->SetVisibility(false);
	DaggerMeshComp->SetVisibility(false);

	BowCenterComp->AttachToComponent(BowMeshComp, FAttachmentTransformRules::SnapToTargetNotIncludingScale, TEXT("BowCenter"));

};
void APlayerCharacter::TakeSniperGun() {

	CurrentPlayerWeapon = WeaponType::SniperGun;

	sniperGunMeshComp->SetVisibility(true);

	BowMeshComp->SetVisibility(false);
	AxeMeshComp->SetVisibility(false);
	SwordMeshComp->SetVisibility(false);
	DaggerMeshComp->SetVisibility(false);

	gunMuzzleComp->AttachToComponent(sniperGunMeshComp, FAttachmentTransformRules::SnapToTargetNotIncludingScale, TEXT("Muzzle"));
	gunMuzzleComp->AddRelativeRotation(FRotator(0, -90, 0));

};

// 플레이어가 줌 인/ 줌 아웃을 할 때 실행되는 함수들의 정의입니다. 

void APlayerCharacter::UpdateSpringArmLength(float DeltaTime)
{
	float currentLength = springArmComponent->TargetArmLength;
	float speed = 5.0;

	float newLength = FMath::FInterpTo(currentLength, springArmTargetLength, DeltaTime, speed);

	springArmComponent->TargetArmLength = newLength;
}

void APlayerCharacter::UpdatePlayerStatusUI()
{
	if (!IsLocallyControlled())
	{
		return;
	}

	if (!IsValid(PlayerStatusWidget))
	{
		return;
	}

	// 체력 전달
	PlayerStatusWidget->UpdateHP(
		CurrentHP,
		MaxHP
	);

	// 레벨 전달
	PlayerStatusWidget->UpdateLevel(
		Level
	);

	// 경험치 전달
	PlayerStatusWidget->UpdateExp(
		CurrentExp,
		MaxExp
	);
}

void APlayerCharacter::CreatePlayerStatusUI()
{
	// 자신의 캐릭터에 대해서만 UI 생성
	if (!IsLocallyControlled())
	{
		return;
	}

	// 이미 생성된 UI가 존재하면 중복 생성 방지
	if (IsValid(PlayerStatusWidget))
	{
		return;
	}

	APlayerController* PC =
		Cast<APlayerController>(GetController());

	if (!IsValid(PC))
	{
		return;
	}

	// Widget 클래스가 할당되었는지 확인
	if (!PlayerStatusWidgetClass)
	{
		return;
	}

	// UI 객체 생성
	PlayerStatusWidget =
		CreateWidget<UPlayerStatusWidget>(
			PC,
			PlayerStatusWidgetClass
		);

	if (IsValid(PlayerStatusWidget))
	{
		// 화면에 UI 표시
		PlayerStatusWidget->AddToViewport();

		// 최초 플레이어 스탯 전달
		UpdatePlayerStatusUI();
	}
}

void APlayerCharacter::InputActionZoom(const struct FInputActionValue& Value) {

	if (Value.Get<bool>()) {

		springArmTargetLength = 50;
		cameraComponent->SetFieldOfView(35.0);

	}
	else {

		springArmTargetLength = 400;
		cameraComponent->SetFieldOfView(90.0);

	}

};

void APlayerCharacter::InputActionEnforceSkill(const struct FInputActionValue& Value) {

	EnforcedSkill = true;

	GetWorld()->GetTimerManager().SetTimer(
		EnforcedSkillHandle,
		this,
		&APlayerCharacter::ResetSkill,
		25.0f,
		false
	);

}

// 플레이어가 몬스터/ 다른 플레이어로부터 데미지를 받을 때 애니메이션과 UI 변경/ 다운 여부 체크를 위해 실행되는 함수의 정의.

void APlayerCharacter::OnDamage(float DamageValue) {

	if (isDeath == true) {
	
		return;
	}



	CurrentHP = CurrentHP - DamageValue;

	HitDamage = DamageValue; 

	UGameplayStatics::PlaySoundAtLocation(
			this,
			HitSound,
			GetActorLocation()
	);

	UpdatePlayerStatusUI();


	// HPProgressBar->UpdateHPBar(static_cast<float>(CurrentHP) / static_cast<float>(MaxHP));

	if (CurrentHP <= 0) {

		CurrentHP = 0;
		CurrentExp = 0;

		Cut_Atk = 0;
		Close_Atk = 0;
		Slash_Atk = 0;
		Rotation_Pen = 0;
		Straight_Atk = 0;

		OnDownAnimation();
		isDeath = true;

		GetWorldTimerManager().SetTimer(
			QuitTimerHandle,
			this,
			&APlayerCharacter::QuitGameAfterDeath,
			5.0f,
			false
		);

		UpdatePlayerStatusUI();

	}
	else {

		OnHitAnimation();
		isDeath = false;
	}

}

void APlayerCharacter::QuitGameAfterDeath()
{
	UKismetSystemLibrary::QuitGame(
		GetWorld(),
		UGameplayStatics::GetPlayerController(GetWorld(), 0),
		EQuitPreference::Quit,
		false
	);
}

// 플레이어가 레벨업을 하게 될 때 호출하는 함수입니다. 

void APlayerCharacter::LevelUp() {

	while(CurrentExp - MaxExp >= 0) {

		CurrentExp -= MaxExp;

		Level += 1;

		Close_Atk *= 1.02;
		Slash_Atk *= 1.02;
		Cut_Atk *= 1.02;
		Rotation_Pen *= 1.02;

		Rock_Armor *= 1.02;
		Thin_Fiber *= 1.02;
		Thick_Fiber *= 1.02;
		Organic_Armor *= 1.02;

		Straight_Atk *= 1.02;

		MaxHP = 150 + 150 * (pow(1.02, Level - 1));
		CurrentHP = MaxHP;
		MaxExp = 100 * pow(1.02, Level - 1);

		UpdatePlayerStatusUI();
	}
}

// 플레이어가 무기를 변경하는 인풋 액션을 입력했을 때 실행되는 무기 교체 함수 정의.

void APlayerCharacter::InputActionDagger(const struct FInputActionValue& Value) {

	StopSkillEffect();
	SelectWeapon(WeaponType::Dagger);
};
void APlayerCharacter::InputActionSword(const struct FInputActionValue& Value) {

	StopSkillEffect();
	SelectWeapon(WeaponType::Sword);
};
void APlayerCharacter::InputActionAxe(const struct FInputActionValue& Value) {

	StopSkillEffect();
	SelectWeapon(WeaponType::Axe);
};
void APlayerCharacter::InputActionBow(const struct FInputActionValue& Value) {

	StopSkillEffect();
	SelectWeapon(WeaponType::Bow);
};
void APlayerCharacter::InputActionGun(const struct FInputActionValue& Value) {

	StopSkillEffect();
	SelectWeapon(WeaponType::SniperGun);
};

void APlayerCharacter::ResetSkill() {

	EnforcedSkill = false;
}

// 플레이어가 단검, 장검, 도끼를 휘두르는 공격/스킬을 사용할 때 검날의 위치를 소켓으로부터 추적해 
// 해당 위치에 충돌한 액터들을 검사해 충돌한 액터들에 대한 특정 행동을 실행하는 함수들의 정의입니다. 

// 추가적으로 단검, 장검, 도끼의 스킬 사용 시의 이펙트 효과를 장착하는 함수를 정의했습니다. 

FVector APlayerCharacter::GetDaggerBladeLocation() const
{
	if (!DaggerMeshComp)
	{
		return FVector::ZeroVector;
	}

	return DaggerMeshComp->GetSocketLocation(
		FName("BladeSocket")
	);
}

void APlayerCharacter::StopSkillEffect()
{
	if (IsValid(ActiveSkillEffectComp))
	{
		// 파티클 시스템 비활성화
		ActiveSkillEffectComp->DeactivateSystem();

		// 컴포넌트 완전히 제거
		ActiveSkillEffectComp->DestroyComponent();

		// 포인터 초기화
		ActiveSkillEffectComp = nullptr;
	}
}

void APlayerCharacter::SpawnDaggerEffect(bool isAttack)
{
	// 공격 중이 아닐 때는 실행하지 않음
	if (!isAttack)
	{
		return;
	}

	// 파티클 또는 무기 컴포넌트가 없으면 종료
	if (!spawnDaggerEffect || !DaggerMeshComp)
	{
		return;
	}

	// 이전 스킬 이펙트가 남아 있다면 방출 중단
	StopSkillEffect();

	// 처음 단검을 들었을 때부터 재생하는 파티클 생성 및 컴포넌트 저장
	if (!EnforcedSkill) {
		ActiveSkillEffectComp =
			UGameplayStatics::SpawnEmitterAttached(
				spawnDaggerEffect,
				DaggerMeshComp,
				FName("BladeSocket"),
				FVector::ZeroVector,
				FRotator::ZeroRotator,
				FVector(0.6f),
				EAttachLocation::SnapToTarget,
				true
			);
	}
	else if(EnforcedSkill) {
	
		ActiveSkillEffectComp =
			UGameplayStatics::SpawnEmitterAttached(
				spawnDaggerEffect,
				DaggerMeshComp,
				FName("BladeSocket"),
				FVector::ZeroVector,
				FRotator::ZeroRotator,
				FVector(1.05f),
				EAttachLocation::SnapToTarget,
				true
			);
	
	}
}

void APlayerCharacter::SpawnSwordEffect(bool isAttack)
{
	// 공격 중이 아닐 때는 실행하지 않음
	if (!isAttack)
	{
		return;
	}

	// 파티클 또는 무기 컴포넌트가 없으면 종료
	if (!spawnSwordEffect || !SwordMeshComp)
	{
		return;
	}

	// 이전 스킬 이펙트가 남아 있다면 방출 중단
	StopSkillEffect();

	// 파티클 생성 및 컴포넌트 저장
	if (!EnforcedSkill) {
	
		ActiveSkillEffectComp =
			UGameplayStatics::SpawnEmitterAttached(
				spawnSwordEffect,
				SwordMeshComp,
				FName("BladeSocket"),
				FVector::ZeroVector,
				FRotator::ZeroRotator,
				FVector(0.7, 0.7, 1.2f),
				EAttachLocation::SnapToTarget,
				true
			);
	
	}
	else if (EnforcedSkill) {
	
		ActiveSkillEffectComp =
			UGameplayStatics::SpawnEmitterAttached(
				spawnSwordEffect,
				SwordMeshComp,
				FName("BladeSocket"),
				FVector::ZeroVector,
				FRotator::ZeroRotator,
				FVector(1.0, 1.0, 1.4f),
				EAttachLocation::SnapToTarget,
				true
			);
	
	}
}

void APlayerCharacter::SpawnAxeEffect(bool isAttack)
{
	// 공격 중이 아닐 때는 실행하지 않음
	if (!isAttack)
	{
		return;
	}

	// 파티클 또는 무기 컴포넌트가 없으면 종료
	if (!spawnAxeEffect || !AxeMeshComp)
	{
		return;
	}

	// 이전 스킬 이펙트가 남아 있다면 방출 중단
	StopSkillEffect();

	// 파티클 생성 및 컴포넌트 저장
	if (!EnforcedSkill) {
	
		ActiveSkillEffectComp =
			UGameplayStatics::SpawnEmitterAttached(
				spawnAxeEffect,
				AxeMeshComp,
				FName("BladeSocket"),
				FVector::ZeroVector,
				FRotator::ZeroRotator,
				FVector(0.7, 0.7f, 0.9),
				EAttachLocation::SnapToTarget,
				true
			);
	
	}
	else if (EnforcedSkill){
	
		ActiveSkillEffectComp =
			UGameplayStatics::SpawnEmitterAttached(
				spawnAxeEffect,
				AxeMeshComp,
				FName("BladeSocket"),
				FVector::ZeroVector,
				FRotator::ZeroRotator,
				FVector(1.05),
				EAttachLocation::SnapToTarget,
				true
			);
	
	}
}

void APlayerCharacter::IncreaseDaggerAttackRange(float Multi)
{
	DaggerTraceRangeMultiplier = Multi;
}

void APlayerCharacter::ResetDaggerAttackRange()
{
	DaggerTraceRangeMultiplier = 1.0f;
}

void APlayerCharacter::IncreaseSwordAttackRange(float Multi)
{
	SwordTraceRangeMultiplier = Multi;
}

void APlayerCharacter::ResetSwordAttackRange()
{
	SwordTraceRangeMultiplier = 1.0f;
}

void APlayerCharacter::IncreaseAxeAttackRange(float Multi)
{
	AxeTraceRangeMultiplier = Multi;
}

void APlayerCharacter::ResetAxeAttackRange()
{
	AxeTraceRangeMultiplier = 1.0f;
}

void APlayerCharacter::StartDaggerTrace()
{
	if (!DaggerMeshComp)
	{
		return;
	}

	// 이번 공격에서 타격한 액터 목록 초기화
	HitActorsThisSwingByDagger.Reset();

	// 첫 프레임의 검날 위치 저장
	PreviousDaggerBladeLocation = GetDaggerBladeLocation();

	// 공격 판정 활성화
	bIsDaggerTracing = true;

	bHasPlayedDaggerSound = false;
}

void APlayerCharacter::StopDaggerTrace()
{
	// 공격 판정 비활성화
	bIsDaggerTracing = false;
}

void APlayerCharacter::CheckDaggerBladeCollision()
{
	// NotifyState의 공격 구간 밖에서는 검사하지 않음
	if (!bIsDaggerTracing || !GetWorld())
	{
		return;
	}

	// 현재 프레임의 검날 위치
	const FVector CurrentBladeLocation =
		GetDaggerBladeLocation();

	TArray<FHitResult> HitResults;

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	// 모든 오브젝트 유형을 검사하도록 설정
	FCollisionObjectQueryParams ObjectParams;
	ObjectParams.AddObjectTypesToQuery(ECC_WorldStatic);
	ObjectParams.AddObjectTypesToQuery(ECC_WorldDynamic);
	ObjectParams.AddObjectTypesToQuery(ECC_Pawn);
	ObjectParams.AddObjectTypesToQuery(ECC_PhysicsBody);
	ObjectParams.AddObjectTypesToQuery(ECC_Vehicle);
	ObjectParams.AddObjectTypesToQuery(ECC_Destructible);

	// 이전 프레임부터 현재 프레임까지 구형 Sweep 충돌 검사
	const bool bHit = GetWorld()->SweepMultiByObjectType(
		HitResults,
		PreviousDaggerBladeLocation,
		CurrentBladeLocation,
		FQuat::Identity,
		ObjectParams,
		FCollisionShape::MakeSphere(DaggerTraceRadius*DaggerTraceRangeMultiplier),
		Params
	);

	if (!bHasPlayedDaggerSound && DaggerSound)
	{
		UGameplayStatics::PlaySoundAtLocation(
			this,
			DaggerSound,
			CurrentBladeLocation
		);

		bHasPlayedDaggerSound = true;
	}

	if (bHit)
	{
		for (const FHitResult& SweepResult : HitResults)
		{
			AActor* HitActor = SweepResult.GetActor();

			if (!IsValid(HitActor) || HitActor == this)
			{
				continue;
			}

			// 액터에서 이름이 "AI"인 기본 서브오브젝트 검색
			UObject* MonsterObject =
				HitActor->GetDefaultSubobjectByName(TEXT("AI"));

			if (!IsValid(MonsterObject))
			{
				continue;
			}

			// UMonsterAI로 캐스팅
			UMonsterAI* MonsterAI =
				Cast<UMonsterAI>(MonsterObject);

			if (!IsValid(MonsterAI))
			{
				continue;
			}

			// 같은 공격 구간에서 이미 타격한 몬스터라면 건너뜀
			if (HitActorsThisSwingByDagger.Contains(HitActor))
			{
				continue;
			}

			// 방어력 확인
			if (MonsterAI->Rock_Armor <= 0.0f)
			{
				UE_LOG(
					LogTemp,
					Warning,
					TEXT("몬스터 방어력이 0 이하입니다: %s"),
					*HitActor->GetName()
				);

				continue;
			}

			// 데미지 계산
			const float Damage1 =
				FMath::Pow(Temp_CloseAtk, 2.0f)*4.5 /MonsterAI->Rock_Armor;

			const float Damage2 =
				FMath::Pow(Temp_CloseAtk, 1.4f)*1.1 /MonsterAI->Thin_Fiber;

			const float Damage3 =
				FMath::Pow(Temp_CloseAtk, 1.0f)*0.9 /MonsterAI->Thick_Fiber;

			const float Damage4 =
				FMath::Pow(Temp_CloseAtk, 1.7f)*1.0 /MonsterAI->Organic_Armor;

			const float Damage = Damage1 * 0.25 + Damage2 * 0.25 + Damage3 * 0.25 + Damage4 * 0.25;

			// 이번 공격 구간에서 타격한 몬스터로 기록
			// 반드시 데미지 적용/ 피격 사운드 재생 전에 추가해야 중복 호출 및 중복 사운드를 방지할 수 있습니다.
			HitActorsThisSwingByDagger.Add(HitActor);

			// 몬스터와 검의 충돌 지점
			const FVector HitLocation = SweepResult.ImpactPoint;

			// 몬스터 충돌 표면의 방향
			const FRotator HitRotation =
				SweepResult.ImpactNormal.Rotation();

			// 몬스터의 특수 피격 이펙트를 스킬 사용 중에만 생성합니다. 
			if (IsValid(DaggerHitEffect) && bIsSkillActive && !EnforcedSkill)
			{
				UGameplayStatics::SpawnEmitterAtLocation(
					GetWorld(),
					DaggerHitEffect,
					HitLocation,
					HitRotation,
					FVector(1.3f, 1.3f, 1.3f),
					true
				);
			}else if (IsValid(DaggerHitEffect) && bIsSkillActive && EnforcedSkill) {
			
				UGameplayStatics::SpawnEmitterAtLocation(
					GetWorld(),
					DaggerHitEffect,
					HitLocation,
					HitRotation,
					FVector(2.5f, 2.5f, 2.5f),
					true
				);
			}

			// 몬스터의 일반 피격 이펙트는 일반 공격과 스킬 사용 모든 경우에 생성합니다. 
			if (IsValid(DaggerHitDefaultEffect))
			{
				UNiagaraFunctionLibrary::SpawnSystemAtLocation(
					GetWorld(),
					DaggerHitDefaultEffect,
					HitLocation,
					HitRotation,
					FVector(7.5f, 7.5f, 7.5f),
					true
				);
			}
			else if (IsValid(DaggerHitDefaultEffect) && bIsSkillActive)
			{
				UNiagaraFunctionLibrary::SpawnSystemAtLocation(
					GetWorld(),
					DaggerHitDefaultEffect,
					HitLocation,
					HitRotation,
					FVector(15.5f, 15.5f, 15.5f),
					true
				);

			}
			else if (IsValid(DaggerHitDefaultEffect) && bIsSkillActive && EnforcedSkill)
			{
				UNiagaraFunctionLibrary::SpawnSystemAtLocation(
					GetWorld(),
					DaggerHitDefaultEffect,
					HitLocation,
					HitRotation,
					FVector(20.5f, 20.5f, 20.5f),
					true
				);
			}

			// 검날에 몬스터가 맞은 부위와 타이밍에 해당 사운드를 재생합니다. 
			UGameplayStatics::PlaySoundAtLocation(
				this,
				DaggerAttackSound,
				CurrentBladeLocation
			);

			if (bIsSkillActive)
			{
				UGameplayStatics::PlaySoundAtLocation(
					this,
					DaggerSkillSound,
					CurrentBladeLocation,
					3.5f
				);
			}
			else if (bIsSkillActive && EnforcedSkill) {
			
				UGameplayStatics::PlaySoundAtLocation(
					this,
					DaggerSkillSound,
					CurrentBladeLocation,
					5.5f
				);
			
			}

			UE_LOG(
				LogTemp,
				Warning,
				TEXT("단검 타격: %s, Damage: %f, Monster_Level : %f, Monster_Rock_Armor: %f"),
				*HitActor->GetName(),
				Damage, MonsterAI->Level, MonsterAI->Rock_Armor
			);

			// 몬스터에게 피해 적용: 공격 구간당 한 번
			MonsterAI->OnMonsterDamage(Damage);
		}
	}

	// 다음 프레임의 시작 위치 갱신
	PreviousDaggerBladeLocation = CurrentBladeLocation;
}

FVector APlayerCharacter::GetAxeBladeLocation() const
{
	if (!AxeMeshComp)
	{
		return FVector::ZeroVector;
	}

	return AxeMeshComp->GetSocketLocation(
		FName("BladeSocket")
	);
}

void APlayerCharacter::StartAxeTrace()
{
	if (!AxeMeshComp)
	{
		return;
	}

	// 이번 공격에서 타격한 액터 목록 초기화
	HitActorsThisSwingByAxe.Reset();

	// 첫 프레임의 검날 위치 저장
	PreviousAxeBladeLocation = GetAxeBladeLocation();

	// 공격 판정 활성화
	bIsAxeTracing = true;

	bHasPlayedAxeSound = false;
}

void APlayerCharacter::StopAxeTrace()
{
	// 공격 판정 비활성화
	bIsAxeTracing = false;
}

void APlayerCharacter::CheckAxeBladeCollision()
{
	if (!bIsAxeTracing || !AxeMeshComp)
	{
		return;
	}

	// 현재 프레임의 검날 위치
	const FVector CurrentBladeLocation =
		GetAxeBladeLocation();

	TArray<FHitResult> HitResults;

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	// 모든 오브젝트 유형을 검사하도록 설정
	FCollisionObjectQueryParams ObjectParams;
	ObjectParams.AddObjectTypesToQuery(ECC_WorldStatic);
	ObjectParams.AddObjectTypesToQuery(ECC_WorldDynamic);
	ObjectParams.AddObjectTypesToQuery(ECC_Pawn);
	ObjectParams.AddObjectTypesToQuery(ECC_PhysicsBody);
	ObjectParams.AddObjectTypesToQuery(ECC_Vehicle);
	ObjectParams.AddObjectTypesToQuery(ECC_Destructible);

	// 이전 프레임부터 현재 프레임까지 구형 Sweep 충돌 검사
	const bool bHit = GetWorld()->SweepMultiByObjectType(
		HitResults,
		PreviousAxeBladeLocation,
		CurrentBladeLocation,
		FQuat::Identity,
		ObjectParams,
		FCollisionShape::MakeSphere(AxeTraceRadius*AxeTraceRangeMultiplier),
		Params
	);

	if (!bHasPlayedAxeSound && AxeSound)
	{
		UGameplayStatics::PlaySoundAtLocation(
			this,
			AxeSound,
			CurrentBladeLocation
		);

		bHasPlayedAxeSound = true;
	}

	if (bHit)
	{
		for (const FHitResult& SweepResult : HitResults)
		{
			AActor* HitActor = SweepResult.GetActor();

			if (!IsValid(HitActor) || HitActor == this)
			{
				continue;
			}

			// 액터에서 이름이 "AI"인 기본 서브오브젝트 검색
			UObject* MonsterObject =
				HitActor->GetDefaultSubobjectByName(TEXT("AI"));

			if (!IsValid(MonsterObject))
			{
				continue;
			}

			// UMonsterAI로 캐스팅
			UMonsterAI* MonsterAI =
				Cast<UMonsterAI>(MonsterObject);

			if (!IsValid(MonsterAI))
			{
				continue;
			}

			// 같은 공격 구간에서 이미 타격한 몬스터라면 건너뜀
			if (HitActorsThisSwingByAxe.Contains(HitActor))
			{
				continue;
			}

			// 방어력 확인
			if (MonsterAI->Thick_Fiber <= 0.0f)
			{
				UE_LOG(
					LogTemp,
					Warning,
					TEXT("몬스터 방어력이 0 이하입니다: %s"),
					*HitActor->GetName()
				);

				continue;
			}

			// 데미지 계산
			const float Damage1 =
				FMath::Pow(Temp_CutAtk, 1.0f) * 0.9 /
				MonsterAI->Rock_Armor;

			const float Damage2 =
				FMath::Pow(Temp_CutAtk, 1.4f) * 1.0 /
				MonsterAI->Thin_Fiber;

			const float Damage3 =
				FMath::Pow(Temp_CutAtk, 2.0f) * 4.5 /
				MonsterAI->Thick_Fiber;

			const float Damage4 =
				FMath::Pow(Temp_CutAtk, 1.7f) * 1.1 /
				MonsterAI->Organic_Armor;

			const float Damage = Damage1 * 0.25 + Damage2 * 0.25 + Damage3 * 0.25 + Damage4 * 0.25;

			// 이번 공격 구간에서 타격한 몬스터로 기록
			// 반드시 데미지 적용 전에 추가해야 중복 호출을 방지할 수 있음
			HitActorsThisSwingByAxe.Add(HitActor);

			// 몬스터와 도끼의 충돌 지점
			const FVector HitLocation = SweepResult.ImpactPoint;

			// 몬스터 충돌 표면의 방향
			const FRotator HitRotation =
				SweepResult.ImpactNormal.Rotation();

			// 몬스터 피격 이펙트를 스킬 사용 중에만 생성합니다. 
			if (IsValid(AxeHitEffect) && bIsSkillActive && !EnforcedSkill)
			{
				UGameplayStatics::SpawnEmitterAtLocation(
					GetWorld(),
					AxeHitEffect,
					HitLocation,
					HitRotation,
					FVector(1.3f, 1.3f, 1.3f),
					true
				);
			}
			else if (IsValid(AxeHitEffect) && bIsSkillActive && EnforcedSkill) {

				UGameplayStatics::SpawnEmitterAtLocation(
					GetWorld(),
					AxeHitEffect,
					HitLocation,
					HitRotation,
					FVector(2.5f, 2.5f, 2.5f),
					true
				);
			}

			if (IsValid(AxeHitDefaultEffect))
			{
				UNiagaraFunctionLibrary::SpawnSystemAtLocation(
					GetWorld(),
					AxeHitDefaultEffect,
					HitLocation,
					HitRotation,
					FVector(7.9f, 7.9f, 7.9f),
					true
				);
			}
			else if (IsValid(AxeHitDefaultEffect) && bIsSkillActive && !EnforcedSkill)
			{
				UNiagaraFunctionLibrary::SpawnSystemAtLocation(
					GetWorld(),
					AxeHitDefaultEffect,
					HitLocation,
					HitRotation,
					FVector(15.5f, 15.5f, 15.5f),
					true
				);
			}
			else if (IsValid(AxeHitDefaultEffect) && bIsSkillActive && EnforcedSkill)
			{
				UNiagaraFunctionLibrary::SpawnSystemAtLocation(
					GetWorld(),
					AxeHitDefaultEffect,
					HitLocation,
					HitRotation,
					FVector(20.9f, 20.9f, 20.9f),
					true
				);
			}

			// 검날에 몬스터가 맞은 부위와 타이밍에 해당 사운드를 재생합니다. 
			UGameplayStatics::PlaySoundAtLocation(
				this,
				AxeAttackSound,
				CurrentBladeLocation
			);

			if (bIsSkillActive)
			{
				UGameplayStatics::PlaySoundAtLocation(
					this,
					AxeSkillSound,
					CurrentBladeLocation,
					3.5f
				);
			}
			else if (bIsSkillActive && EnforcedSkill) {

				UGameplayStatics::PlaySoundAtLocation(
					this,
					AxeSkillSound,
					CurrentBladeLocation,
					5.5f
				);

			}

			UE_LOG(
				LogTemp,
				Warning,
				TEXT("도끼 타격: %s, Damage: %f, Monster_Level : %f"),
				*HitActor->GetName(),
				Damage,
				MonsterAI->Level
			);

			// 몬스터에게 피해 적용: 공격 구간당 한 번
			MonsterAI->OnMonsterDamage(Damage);
		}
	}

	// 다음 프레임의 시작 위치 갱신
	PreviousAxeBladeLocation = CurrentBladeLocation;
}

FVector APlayerCharacter::GetSwordBladeLocation() const
{
	if (!SwordMeshComp)
	{
		return FVector::ZeroVector;
	}

	return SwordMeshComp->GetSocketLocation(
		FName("BladeSocket")
	);
}

void APlayerCharacter::StartSwordTrace()
{
	if (!SwordMeshComp)
	{
		return;
	}

	// 이번 공격에서 타격한 액터 목록 초기화
	HitActorsThisSwingBySword.Reset();

	// 첫 프레임의 검날 위치 저장
	PreviousSwordBladeLocation = GetSwordBladeLocation();

	// 공격 판정 활성화
	bIsSwordTracing = true;

	bHasPlayedSwordSound = false;

}

void APlayerCharacter::StopSwordTrace()
{
	// 공격 판정 비활성화
	bIsSwordTracing = false;
}

void APlayerCharacter::CheckSwordBladeCollision()
{
	if (!bIsSwordTracing || !SwordMeshComp)
	{
		return;
	}

	// 현재 프레임의 검날 위치
	const FVector CurrentBladeLocation =
		GetSwordBladeLocation();

	TArray<FHitResult> HitResults;

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	// 모든 오브젝트 유형을 검사하도록 설정
	FCollisionObjectQueryParams ObjectParams;
	ObjectParams.AddObjectTypesToQuery(ECC_WorldStatic);
	ObjectParams.AddObjectTypesToQuery(ECC_WorldDynamic);
	ObjectParams.AddObjectTypesToQuery(ECC_Pawn);
	ObjectParams.AddObjectTypesToQuery(ECC_PhysicsBody);
	ObjectParams.AddObjectTypesToQuery(ECC_Vehicle);
	ObjectParams.AddObjectTypesToQuery(ECC_Destructible);

	// 이전 프레임부터 현재 프레임까지 구형 Sweep 충돌 검사
	const bool bHit = GetWorld()->SweepMultiByObjectType(
		HitResults,
		PreviousSwordBladeLocation,
		CurrentBladeLocation,
		FQuat::Identity,
		ObjectParams,
		FCollisionShape::MakeSphere(SwordTraceRadius * SwordTraceRangeMultiplier),
		Params
	);

	if (!bHasPlayedSwordSound && SwordSound)
	{
		UGameplayStatics::PlaySoundAtLocation(
			this,
			SwordSound,
			CurrentBladeLocation
		);

		bHasPlayedSwordSound = true;
	}

	if (bHit)
	{
		for (const FHitResult& SweepResult : HitResults)
		{
			AActor* HitActor = SweepResult.GetActor();

			if (!IsValid(HitActor) || HitActor == this)
			{
				continue;
			}

			// 액터에서 이름이 "AI"인 기본 서브오브젝트 검색
			UObject* MonsterObject =
				HitActor->GetDefaultSubobjectByName(TEXT("AI"));

			if (!IsValid(MonsterObject))
			{
				continue;
			}

			// UMonsterAI로 캐스팅
			UMonsterAI* MonsterAI =
				Cast<UMonsterAI>(MonsterObject);

			if (!IsValid(MonsterAI))
			{
				continue;
			}

			// 같은 공격 구간에서 이미 타격한 몬스터라면 건너뜀
			if (HitActorsThisSwingBySword.Contains(HitActor))
			{
				continue;
			}

			// 방어력 확인
			if (MonsterAI->Thin_Fiber <= 0.0f)
			{
				UE_LOG(
					LogTemp,
					Warning,
					TEXT("몬스터 방어력이 0 이하입니다: %s"),
					*HitActor->GetName()
				);

				continue;
			}

			// 데미지 계산
			const float Damage1 = 
				FMath::Pow(Temp_SlashAtk, 1.0f) * 0.9 /
				MonsterAI->Rock_Armor;

			const float Damage2 =
				FMath::Pow(Temp_SlashAtk, 2.0f) * 4.5 /
				MonsterAI->Thin_Fiber;

			const float Damage3 =
				FMath::Pow(Temp_SlashAtk, 1.4f) * 1.0 /
				MonsterAI->Thick_Fiber;

			const float Damage4 =
				FMath::Pow(Temp_SlashAtk, 1.7f) * 1.1 /
				MonsterAI->Organic_Armor;

			const float Damage = Damage1 * 0.25 + Damage2 * 0.25 + Damage3 * 0.25 + Damage4 * 0.25;

			// 이번 공격 구간에서 타격한 몬스터로 기록
			// 반드시 데미지 적용 전에 추가해야 중복 호출을 방지할 수 있음
			HitActorsThisSwingBySword.Add(HitActor);

			// 몬스터와 검의 충돌 지점
			const FVector HitLocation = SweepResult.ImpactPoint;

			// 몬스터 충돌 표면의 방향
			const FRotator HitRotation =
				SweepResult.ImpactNormal.Rotation();

			// 몬스터 피격 이펙트를 스킬 사용 중에만 생성합니다. 
			if (IsValid(SwordHitEffect) && bIsSkillActive && !EnforcedSkill)
			{
				UGameplayStatics::SpawnEmitterAtLocation(
					GetWorld(),
					SwordHitEffect,
					HitLocation,
					HitRotation,
					FVector(1.3f, 1.3f, 1.3f),
					true
				);
			}else if (IsValid(SwordHitEffect) && bIsSkillActive && EnforcedSkill) {

				UGameplayStatics::SpawnEmitterAtLocation(
					GetWorld(),
					SwordHitEffect,
					HitLocation,
					HitRotation,
					FVector(2.5f, 2.5f, 2.5f),
					true
				);
			}

			if (IsValid(SwordHitDefaultEffect))
			{
				UNiagaraFunctionLibrary::SpawnSystemAtLocation(
					GetWorld(),
					SwordHitDefaultEffect,
					HitLocation,
					HitRotation,
					FVector(8.9f, 8.9f, 8.9f),
					true
				);
			}
			else if (IsValid(SwordHitDefaultEffect) && bIsSkillActive && !EnforcedSkill)
			{
				UNiagaraFunctionLibrary::SpawnSystemAtLocation(
					GetWorld(),
					SwordHitDefaultEffect,
					HitLocation,
					HitRotation,
					FVector(15.9f, 15.9f, 15.9f),
					true
				);
			}
			else if (IsValid(SwordHitDefaultEffect) && bIsSkillActive && EnforcedSkill)
			{
				UNiagaraFunctionLibrary::SpawnSystemAtLocation(
					GetWorld(),
					SwordHitDefaultEffect,
					HitLocation,
					HitRotation,
					FVector(20.9f, 20.9f, 20.9f),
					true
				);
			}

			// 검날에 몬스터가 맞은 부위와 타이밍에 해당 사운드를 재생합니다. 
			UGameplayStatics::PlaySoundAtLocation(
				this,
				SwordAttackSound,
				CurrentBladeLocation
			);

			if (bIsSkillActive)
			{
				UGameplayStatics::PlaySoundAtLocation(
					this,
					SwordSkillSound,
					CurrentBladeLocation,
					3.5f
				);
			}
			else if (bIsSkillActive && EnforcedSkill) {

				UGameplayStatics::PlaySoundAtLocation(
					this,
					SwordSkillSound,
					CurrentBladeLocation,
					5.5f
				);

			}
			UE_LOG(
				LogTemp,
				Warning,
				TEXT("장검 타격: %s, Damage: %f, Monster_Level : %f"),
				*HitActor->GetName(),
				Damage,
				MonsterAI->Level );

			// 몬스터에게 피해 적용: 공격 구간당 한 번
			MonsterAI->OnMonsterDamage(Damage);
		}
	}


	// 다음 프레임의 시작 위치 갱신
	PreviousSwordBladeLocation = CurrentBladeLocation;
}

// 플레이어가 공격 키인 왼쪽 마우스 키를 클릭했을 때 각 무기 별로 공격하는 애니메이션의 재생과 입히는 데미지의 타입을 다르게 구분하여 정의. 

void APlayerCharacter::InputActionAttack(const struct FInputActionValue& Value) {

	// Input Action Fire 를 client 일 때는 server 측 fire 를 호출하게끔 바꾸고, Server Host 일 때는 client 측 fire 를 호출하게끔 수정합니다. 
	bool IsAttack = Value.Get<bool>();

	if (IsAttack){
	
		if (CurrentPlayerWeapon == WeaponType::Dagger) {

			StopSkillEffect();
			OnDaggerAttack();
		}
		else if (CurrentPlayerWeapon == WeaponType::Sword) {

			StopSkillEffect();
			OnSwordAttack();
		}
		else if (CurrentPlayerWeapon == WeaponType::Axe) {

			StopSkillEffect();
			OnAxeAttack();
		}
		else if (CurrentPlayerWeapon == WeaponType::Bow) {

			StopSkillEffect();
			OnBowAttack();
			FireArrow();
		}
		else if (CurrentPlayerWeapon == WeaponType::SniperGun) {

			StopSkillEffect();
			OnSniperGunAttack();
			FireGun();
		}
	}
};

void APlayerCharacter::InputActionQSkill(const struct FInputActionValue& Value) {

	bool IsAttack = Value.Get<bool>();

	if (IsAttack) {

		if (CurrentPlayerWeapon == WeaponType::Dagger) {

			SpawnDaggerEffect(IsAttack);
			OnDaggerSkillQ();
		}
		else if (CurrentPlayerWeapon == WeaponType::Sword) {

			SpawnSwordEffect(IsAttack);
			OnSwordSkillQ();
		}
		else if (CurrentPlayerWeapon == WeaponType::Axe) {

			SpawnAxeEffect(IsAttack);
			OnAxeSkillQ();
		}
		else if (CurrentPlayerWeapon == WeaponType::Bow) {

			OnBowSkillQ();
			FireArrow();
		}
		else if (CurrentPlayerWeapon == WeaponType::SniperGun) {

			OnSniperGunSkillQ();
			FireGun();
		}
	}
};
void APlayerCharacter::InputActionESkill(const struct FInputActionValue& Value) {

	bool IsAttack = Value.Get<bool>();

	if (IsAttack) {

		if (CurrentPlayerWeapon == WeaponType::Dagger) {

			SpawnDaggerEffect(IsAttack);
			OnDaggerSkillE();
		}
		else if (CurrentPlayerWeapon == WeaponType::Sword) {

			SpawnSwordEffect(IsAttack);
			OnSwordSkillE();
		}
		else if (CurrentPlayerWeapon == WeaponType::Axe) {

			SpawnAxeEffect(IsAttack);
			OnAxeSkillE();
		}
		else if (CurrentPlayerWeapon == WeaponType::Bow) {

			OnBowSkillE();
			FireArrow();
		}
		else if (CurrentPlayerWeapon == WeaponType::SniperGun) {

			OnSniperGunSkillE();
			FireGun();
		}
	}
};
void APlayerCharacter::InputActionRSkill(const struct FInputActionValue& Value) {

	bool IsAttack = Value.Get<bool>();

	if (IsAttack) {

		if (CurrentPlayerWeapon == WeaponType::Dagger) {

			SpawnDaggerEffect(IsAttack);
			OnDaggerSkillR();
		}
		else if (CurrentPlayerWeapon == WeaponType::Sword) {

			SpawnSwordEffect(IsAttack);
			OnSwordSkillR();
		}
		else if (CurrentPlayerWeapon == WeaponType::Axe) {

			SpawnAxeEffect(IsAttack);
			OnAxeSkillR();
		}
		else if (CurrentPlayerWeapon == WeaponType::Bow) {

			OnBowSkillR();
			FireArrow();
		}
		else if (CurrentPlayerWeapon == WeaponType::SniperGun) {

			OnSniperGunSkillR();
			FireGun();
		}
	}
};
void APlayerCharacter::InputActionFSkill(const struct FInputActionValue& Value) {

	bool IsAttack = Value.Get<bool>();

	if (IsAttack) {

		if (CurrentPlayerWeapon == WeaponType::Dagger) {

			SpawnDaggerEffect(IsAttack);
			OnDaggerSkillF();
		}
		else if (CurrentPlayerWeapon == WeaponType::Sword) {

			SpawnSwordEffect(IsAttack);
			OnSwordSkillF();
		}
		else if (CurrentPlayerWeapon == WeaponType::Axe) {

			SpawnAxeEffect(IsAttack);
			OnAxeSkillF();
		}
		else if (CurrentPlayerWeapon == WeaponType::Bow) {

			OnBowSkillF();
			FireArrow();
		}
		else if (CurrentPlayerWeapon == WeaponType::SniperGun) {

			OnSniperGunSkillF();
			FireGun();
		}
	}
};

// 플레이어가 총알을 발사했을 때 날아가는 투사체를 정의합니다. 

void APlayerCharacter::FireGun() {

	gunMuzzleComp->SetActive(true);

	FTransform firePosition = sniperGunMeshComp->GetSocketTransform(TEXT("Muzzle"));

	FVector startLocation = cameraComponent->GetComponentLocation();
	FVector endLocation = cameraComponent->GetComponentLocation() + cameraComponent->GetForwardVector() * 15000;

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.Instigator = this;

	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	ASniperBullet* sniperBullet = GetWorld()->SpawnActor<ASniperBullet>(SniperClass, firePosition, SpawnParams);

	if (sniperBullet == nullptr) { return;  }

	sniperBullet->SetActorTransform(firePosition);
	sniperBullet->SetVelocity(firePosition.GetLocation(), endLocation );

};
void APlayerCharacter::FireStopGun() {


};
void APlayerCharacter::FireArrow() {

	BowCenterComp->SetActive(true);

	FTransform firePosition = BowMeshComp->GetSocketTransform(TEXT("BowCenter"));

	FVector endLocation = cameraComponent->GetComponentLocation() + cameraComponent->GetForwardVector() * 15000;

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.Instigator = this;

	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	AArrow* arrow = GetWorld()->SpawnActor<AArrow>(ArrowClass, firePosition, SpawnParams);

	if (arrow == nullptr) { return; }

	arrow->SetActorTransform(firePosition);
	arrow->SetVelocity(firePosition.GetLocation(), endLocation);

};
void APlayerCharacter::FireStopArrow() {


};

// 플레이어가 단검/검/도끼/화살/총으로 공격했을 경우에 재생하는 애니메이션을 실행하는 함수들의 정의. 

void APlayerCharacter::PlayWeaponAttackMontage(
	UAnimMontage* AttackMontage, float PlaySpeed)
{
	// 1. 재생할 애니메이션이 지정되어 있는지 확인
	if (AttackMontage == nullptr)
	{
		UE_LOG(LogTemp, Warning,
			TEXT("AttackMontage is nullptr"));
		return;
	}

	// 2. 캐릭터의 Skeletal Mesh에서 AnimInstance 가져오기
	UAnimInstance* AnimInstance =
		GetMesh()->GetAnimInstance();

	if (AnimInstance == nullptr)
	{
		UE_LOG(LogTemp, Warning,
			TEXT("AnimInstance is nullptr"));
		return;
	}

	// 3. 공격 애니메이션 재생 속도 =1.0배.
	AnimInstance->Montage_Play(AttackMontage, Temp_AttackSpeed);

}

void APlayerCharacter::OnSkillMontageEnded(
	UAnimMontage* Montage,
	bool bInterrupted)
{

	// 이전 스킬의 종료 이벤트라면 무시
	if (Montage != CurrentSkillMontage.Get())
	{
		return;
	}

	// 동일한 몽타주가 다시 재생 중인 경우도 확인
	UAnimInstance* AnimInstance =
		GetMesh()->GetAnimInstance();

	if (AnimInstance &&
		Montage &&
		AnimInstance->Montage_IsActive(Montage))
	{
		return;
	}

	ResetDaggerAttackRange();
	ResetSwordAttackRange();
	ResetAxeAttackRange();

	bIsSkillActive = false;
	CurrentSkillMontage = nullptr;
}

void APlayerCharacter::MakePlayerAttackFast(float atkSpeed) {

	Temp_AttackSpeed = atkSpeed;

};

void APlayerCharacter::MakePlayerAttackSpeedStable() {

	Temp_AttackSpeed = AttackSpeed; 

}

void APlayerCharacter::OnDaggerAttack() {

	if (!EnforcedSkill) {

		Temp_CloseAtk = Close_Atk*1.5;
		PlayWeaponAttackMontage(DaggerAttackMontage, AttackSpeed * 2.5);
	}
	else if (EnforcedSkill) {
		Temp_CloseAtk = Close_Atk*2.0;
		PlayWeaponAttackMontage(DaggerAttackMontage, AttackSpeed * 4.5);
	}
};
void APlayerCharacter::OnDaggerSkillQ() {

	CurrentSkillMontage = DaggerSkillQMontage;
	bIsSkillActive = true;

	if (!EnforcedSkill) {
		IncreaseDaggerAttackRange(4.5f);
	}
	else if (EnforcedSkill) {
		IncreaseDaggerAttackRange(5.5f);
	}

	if (!EnforcedSkill) {
		MakePlayerCloseAtkIncrease(2.3);

		MakePlayerAttackFast(3.8);
	}
	else if (EnforcedSkill) {

		MakePlayerCloseAtkIncrease(4.5);

		MakePlayerAttackFast(6.2);
	}

	if (!bIsSpeedBoostActive)
	{
		StartSpeedBoost();
	}

	PlayWeaponAttackMontage(DaggerSkillQMontage, AttackSpeed);

	// 몽타주 종료 이벤트 연결
	UAnimInstance* AnimInstance =
		GetMesh()->GetAnimInstance();

	if (AnimInstance &&
		DaggerSkillQMontage &&
		AnimInstance->Montage_IsActive(DaggerSkillQMontage))
	{

		FOnMontageEnded EndDelegate;

		EndDelegate.BindUObject(
			this,
			&APlayerCharacter::OnSkillMontageEnded
		);

		AnimInstance->Montage_SetEndDelegate(
			EndDelegate,
			DaggerSkillQMontage
		);
	}
	else
	{
		UE_LOG(LogTemp, Warning,
			TEXT("Skill Montage Check Failed"));

		CurrentSkillMontage = nullptr;

		// 몽타주 재생 실패 시 상태 해제
		bIsSkillActive = false;

		ResetDaggerAttackRange();
	}

	GetWorld()->GetTimerManager().SetTimer(
		SkillQTimerHandle,
		this,
		&APlayerCharacter::MakePlayerAttackSpeedStable,
		12.0f,
		false
	);

	GetWorld()->GetTimerManager().SetTimer(
		SkillTimerHandle,
		this,
		&APlayerCharacter::MakePlayerCloseAtkStable,
		5.0f,
		false
	);
};

void APlayerCharacter::StartSpeedBoost()
{
	if (bIsSpeedBoostActive)
	{
		return;
	}

	// 기존 이동속도 저장
	OriginalMoveSpeed =
		GetCharacterMovement()->MaxWalkSpeed;

	// 스킬 활성화
	bIsSpeedBoostActive = true;

	// 실제 캐릭터 이동속도 증가
	GetCharacterMovement()->MaxWalkSpeed =
		BoostedMoveSpeed;

	// 10초 후 스킬 종료 함수 실행
	GetWorldTimerManager().SetTimer(
		SpeedBoostTimerHandle,
		this,
		&APlayerCharacter::EndSpeedBoost,
		SpeedBoostDuration,
		false
	);
}

void APlayerCharacter::EndSpeedBoost()
{
	// 스킬 비활성화
	bIsSpeedBoostActive = false;

	// 기존 이동속도로 복구
	GetCharacterMovement()->MaxWalkSpeed =
		OriginalMoveSpeed;

	GetWorldTimerManager().ClearTimer(
		SpeedBoostTimerHandle
	);
}

void APlayerCharacter::OnDaggerSkillE() {

	CurrentSkillMontage = DaggerSkillEMontage;
	bIsSkillActive = true;

	if (!EnforcedSkill) {
		IncreaseDaggerAttackRange(4.5f);
	}
	else if (EnforcedSkill) {
		IncreaseDaggerAttackRange(5.5f);
	}

	if (!EnforcedSkill) {
		MakePlayerCloseAtkIncrease(2.3);

		MakePlayerAttackFast(3.8);
	}
	else if (EnforcedSkill) {

		MakePlayerCloseAtkIncrease(4.5);

		MakePlayerAttackFast(6.2);
	}

	PlayWeaponAttackMontage(DaggerSkillEMontage, AttackSpeed);

	if (!bIsSpeedBoostActive)
	{
		StartSpeedBoost();
	}

	// 몽타주 종료 이벤트 연결
	UAnimInstance* AnimInstance =
		GetMesh()->GetAnimInstance();

	if (AnimInstance &&
		DaggerSkillEMontage &&
		AnimInstance->Montage_IsActive(DaggerSkillEMontage))
	{

		FOnMontageEnded EndDelegate;

		EndDelegate.BindUObject(
			this,
			&APlayerCharacter::OnSkillMontageEnded
		);

		AnimInstance->Montage_SetEndDelegate(
			EndDelegate,
			DaggerSkillEMontage
		);
	}
	else
	{
		UE_LOG(LogTemp, Warning,
			TEXT("Skill Montage Check Failed"));
		// 몽타주 재생 실패 시 상태 해제
		bIsSkillActive = false;

		ResetDaggerAttackRange();
	}

	GetWorld()->GetTimerManager().SetTimer(
		SkillTimerHandle,
		this,
		&APlayerCharacter::MakePlayerCloseAtkStable,
		5.0f,
		false
	);

	GetWorld()->GetTimerManager().SetTimer(
		SkillQTimerHandle,
		this,
		&APlayerCharacter::MakePlayerAttackSpeedStable,
		12.0f,
		false
	);
};
void APlayerCharacter::OnDaggerSkillR() {

	CurrentSkillMontage = DaggerSkillRMontage;

	bIsSkillActive = true;


	if (!EnforcedSkill) {
		IncreaseDaggerAttackRange(3.5f);
	}
	else if (EnforcedSkill) {
		IncreaseDaggerAttackRange(5.5f);
	}

	if (!EnforcedSkill) {
		MakePlayerCloseAtkIncrease(2.3);

		MakePlayerAttackFast(3.8);
	}
	else if (EnforcedSkill) {

		MakePlayerCloseAtkIncrease(4.5);

		MakePlayerAttackFast(6.2);
	}

	PlayWeaponAttackMontage(DaggerSkillRMontage, AttackSpeed);

	if (!bIsSpeedBoostActive)
	{
		StartSpeedBoost();
	}

	// 몽타주 종료 이벤트 연결
	UAnimInstance* AnimInstance =
		GetMesh()->GetAnimInstance();

	if (AnimInstance &&
		DaggerSkillRMontage &&
		AnimInstance->Montage_IsActive(DaggerSkillRMontage))
	{

		FOnMontageEnded EndDelegate;

		EndDelegate.BindUObject(
			this,
			&APlayerCharacter::OnSkillMontageEnded
		);

		AnimInstance->Montage_SetEndDelegate(
			EndDelegate,
			DaggerSkillRMontage
		);
	}
	else
	{
		UE_LOG(LogTemp, Warning,
			TEXT("Skill Montage Check Failed"));

		// 몽타주 재생 실패 시 상태 해제
		bIsSkillActive = false;
	}

	GetWorld()->GetTimerManager().SetTimer(
		SkillTimerHandle,
		this,
		&APlayerCharacter::MakePlayerCloseAtkStable,
		5.0f,
		false
	);

	GetWorld()->GetTimerManager().SetTimer(
		SkillQTimerHandle,
		this,
		&APlayerCharacter::MakePlayerAttackSpeedStable,
		12.0f,
		false
	);
};
void APlayerCharacter::OnDaggerSkillF() {

	CurrentSkillMontage = DaggerSkillFMontage;

	bIsSkillActive = true;

	if (!EnforcedSkill) {
		IncreaseDaggerAttackRange(3.5f);
	}
	else if (EnforcedSkill) {
		IncreaseDaggerAttackRange(5.5f);
	}

	if (!EnforcedSkill) {
		MakePlayerCloseAtkIncrease(2.3);

		MakePlayerAttackFast(3.8);
	}
	else if (EnforcedSkill) {

		MakePlayerCloseAtkIncrease(4.5);

		MakePlayerAttackFast(6.2);
	}

	PlayWeaponAttackMontage(DaggerSkillFMontage, AttackSpeed);

	if (!bIsSpeedBoostActive)
	{
		StartSpeedBoost();
	}

	// 몽타주 종료 이벤트 연결
	UAnimInstance* AnimInstance =
		GetMesh()->GetAnimInstance();

	if (AnimInstance &&
		DaggerSkillFMontage &&
		AnimInstance->Montage_IsActive(DaggerSkillFMontage))
	{

		FOnMontageEnded EndDelegate;

		EndDelegate.BindUObject(
			this,
			&APlayerCharacter::OnSkillMontageEnded
		);

		AnimInstance->Montage_SetEndDelegate(
			EndDelegate,
			DaggerSkillFMontage
		);
	}
	else
	{
		UE_LOG(LogTemp, Warning,
			TEXT("Skill Montage Check Failed"));
		// 몽타주 재생 실패 시 상태 해제
		bIsSkillActive = false;
	}

	GetWorld()->GetTimerManager().SetTimer(
		SkillTimerHandle,
		this,
		&APlayerCharacter::MakePlayerCloseAtkStable,
		5.0f,
		false
	);

	GetWorld()->GetTimerManager().SetTimer(
		SkillQTimerHandle,
		this,
		&APlayerCharacter::MakePlayerAttackSpeedStable,
		12.0f,
		false
	);
};

void APlayerCharacter::OnSwordAttack() {

	if (!EnforcedSkill) {

		Temp_SlashAtk = Slash_Atk*1.5;
		PlayWeaponAttackMontage(SwordAttackMontage, AttackSpeed * 2.5);
	}
	else if (EnforcedSkill) {
		Temp_SlashAtk = Slash_Atk * 2.5;
		PlayWeaponAttackMontage(SwordAttackMontage, AttackSpeed * 4.5);
	}

};
void APlayerCharacter::OnSwordSkillQ() {

	CurrentSkillMontage = SwordSkillQMontage;
	bIsSkillActive = true;

	if (!EnforcedSkill) {
		IncreaseSwordAttackRange(3.9f);

		MakePlayerAttackFast(3.8);
	}
	else if (EnforcedSkill) {
		IncreaseSwordAttackRange(5.0f);

		MakePlayerAttackFast(5.7);
	}

	if (!EnforcedSkill) {
		MakePlayerSlashAtkIncrease(2.4);
	}
	else if (EnforcedSkill) {

		MakePlayerSlashAtkIncrease(4.0);
	}

	if (!bIsSpeedBoostActive)
	{
		StartSpeedBoost();
	}

	PlayWeaponAttackMontage(SwordSkillQMontage, AttackSpeed);

	// 몽타주 종료 이벤트 연결
	UAnimInstance* AnimInstance =
		GetMesh()->GetAnimInstance();

	if (AnimInstance &&
		SwordSkillQMontage &&
		AnimInstance->Montage_IsActive(SwordSkillQMontage))
	{

		FOnMontageEnded EndDelegate;

		EndDelegate.BindUObject(
			this,
			&APlayerCharacter::OnSkillMontageEnded
		);

		AnimInstance->Montage_SetEndDelegate(
			EndDelegate,
			SwordSkillQMontage
		);
	}
	else
	{

		UE_LOG(LogTemp, Warning,
			TEXT("Skill Montage Check Failed"));
		// 몽타주 재생 실패 시 상태 해제
		bIsSkillActive = false;
	}

	GetWorld()->GetTimerManager().SetTimer(
		SkillQTimerHandle,
		this,
		&APlayerCharacter::MakePlayerAttackSpeedStable,
		12.0f,
		false
	);

	GetWorld()->GetTimerManager().SetTimer(
		SkillTimerHandle,
		this,
		&APlayerCharacter::MakePlayerSlashAtkStable,
		5.0f,
		false
	);
};
void APlayerCharacter::OnSwordSkillE() {

	CurrentSkillMontage = SwordSkillEMontage;

	bIsSkillActive = true;

	if (!EnforcedSkill) {
		IncreaseSwordAttackRange(3.9f);

		MakePlayerAttackFast(3.8);
	}
	else if (EnforcedSkill) {
		IncreaseSwordAttackRange(5.0f);

		MakePlayerAttackFast(5.7);
	}

	if (!EnforcedSkill) {
		MakePlayerSlashAtkIncrease(2.4);
	}
	else if (EnforcedSkill) {

		MakePlayerSlashAtkIncrease(4.0);
	}

	if (!bIsSpeedBoostActive)
	{
		StartSpeedBoost();
	}

	PlayWeaponAttackMontage(SwordSkillEMontage, AttackSpeed);

	// 몽타주 종료 이벤트 연결
	UAnimInstance* AnimInstance =
		GetMesh()->GetAnimInstance();

	if (AnimInstance &&
		SwordSkillEMontage &&
		AnimInstance->Montage_IsActive(SwordSkillEMontage))
	{
	
		FOnMontageEnded EndDelegate;

		EndDelegate.BindUObject(
			this,
			&APlayerCharacter::OnSkillMontageEnded
		);

		AnimInstance->Montage_SetEndDelegate(
			EndDelegate,
			SwordSkillEMontage
		);
	}
	else
	{

		UE_LOG(LogTemp, Warning,
			TEXT("Skill Montage Check Failed"));

		// 몽타주 재생 실패 시 상태 해제
		bIsSkillActive = false;
	}

	if (!bIsSpeedBoostActive)
	{
		StartSpeedBoost();
	}

	GetWorld()->GetTimerManager().SetTimer(
		SkillTimerHandle,
		this,
		&APlayerCharacter::MakePlayerSlashAtkStable,
		5.0f,
		false
	);

	GetWorld()->GetTimerManager().SetTimer(
		SkillQTimerHandle,
		this,
		&APlayerCharacter::MakePlayerAttackSpeedStable,
		12.0f,
		false
	);
};
void APlayerCharacter::OnSwordSkillR() {

	CurrentSkillMontage = SwordSkillRMontage;

	bIsSkillActive = true;

	if (!EnforcedSkill) {
		IncreaseSwordAttackRange(6.9f);

		MakePlayerAttackFast(3.8);
	}
	else if (EnforcedSkill) {
		IncreaseSwordAttackRange(8.0f);

		MakePlayerAttackFast(5.7);
	}

	if (!EnforcedSkill) {
		MakePlayerSlashAtkIncrease(2.4);
	}
	else if (EnforcedSkill) {

		MakePlayerSlashAtkIncrease(4.0);
	}

	if (!bIsSpeedBoostActive)
	{
		StartSpeedBoost();
	}


	PlayWeaponAttackMontage(SwordSkillRMontage, AttackSpeed);

	// 몽타주 종료 이벤트 연결
	UAnimInstance* AnimInstance =
		GetMesh()->GetAnimInstance();

	if (AnimInstance &&
		SwordSkillRMontage &&
		AnimInstance->Montage_IsActive(SwordSkillRMontage))
	{

		FOnMontageEnded EndDelegate;

		EndDelegate.BindUObject(
			this,
			&APlayerCharacter::OnSkillMontageEnded
		);

		AnimInstance->Montage_SetEndDelegate(
			EndDelegate,
			SwordSkillRMontage
		);
	}
	else
	{

		UE_LOG(LogTemp, Warning,
			TEXT("Skill Montage Check Failed"));

		// 몽타주 재생 실패 시 상태 해제
		bIsSkillActive = false;
	}

	if (!bIsSpeedBoostActive)
	{
		StartSpeedBoost();
	}

	GetWorld()->GetTimerManager().SetTimer(
		SkillTimerHandle,
		this,
		&APlayerCharacter::MakePlayerSlashAtkStable,
		5.0f,
		false
	);

	GetWorld()->GetTimerManager().SetTimer(
		SkillQTimerHandle,
		this,
		&APlayerCharacter::MakePlayerAttackSpeedStable,
		12.0f,
		false
	);
};
void APlayerCharacter::OnSwordSkillF() {

	CurrentSkillMontage = SwordSkillFMontage;
	bIsSkillActive = true;

	if (!bIsSpeedBoostActive)
	{
		StartSpeedBoost();
	}

	if (!EnforcedSkill) {
		IncreaseSwordAttackRange(5.9f);

		MakePlayerAttackFast(3.8);
	}
	else if (EnforcedSkill) {
		IncreaseSwordAttackRange(6.0f);

		MakePlayerAttackFast(5.7);
	}

	if (!EnforcedSkill) {
		MakePlayerSlashAtkIncrease(2.4);
	}
	else if (EnforcedSkill) {

		MakePlayerSlashAtkIncrease(4.0);
	}

	PlayWeaponAttackMontage(SwordSkillFMontage, AttackSpeed);

	// 몽타주 종료 이벤트 연결
	UAnimInstance* AnimInstance =
		GetMesh()->GetAnimInstance();

	if (AnimInstance &&
		SwordSkillFMontage &&
		AnimInstance->Montage_IsActive(SwordSkillFMontage))
	{

		FOnMontageEnded EndDelegate;

		EndDelegate.BindUObject(
			this,
			&APlayerCharacter::OnSkillMontageEnded
		);

		AnimInstance->Montage_SetEndDelegate(
			EndDelegate,
			SwordSkillFMontage
		);
	}
	else
	{
		UE_LOG(LogTemp, Warning,
			TEXT("Skill Montage Check Failed"));

		// 몽타주 재생 실패 시 상태 해제
		bIsSkillActive = false;
	}

	GetWorld()->GetTimerManager().SetTimer(
		SkillTimerHandle,
		this,
		&APlayerCharacter::MakePlayerSlashAtkStable,
		5.0f,
		false
	);

	GetWorld()->GetTimerManager().SetTimer(
		SkillQTimerHandle,
		this,
		&APlayerCharacter::MakePlayerAttackSpeedStable,
		12.0f,
		false
	);
};

void APlayerCharacter::OnAxeAttack() {


	if (!EnforcedSkill) {

		Temp_CutAtk = Cut_Atk * 1.5;
		PlayWeaponAttackMontage(AxeAttackMontage, AttackSpeed * 2.5);
	}
	else if (EnforcedSkill) {
		Temp_CutAtk = Cut_Atk * 2.5;
		PlayWeaponAttackMontage(AxeAttackMontage, AttackSpeed * 4.5);
	}
};
void APlayerCharacter::OnAxeSkillQ() {

	CurrentSkillMontage = AxeSkillQMontage;

	bIsSkillActive = true;

	if (!bIsSpeedBoostActive)
	{
		StartSpeedBoost();
	}

	if (!EnforcedSkill) {
		IncreaseAxeAttackRange(5.5f);

		MakePlayerAttackFast(3.8);
	}
	else if (EnforcedSkill) {
		IncreaseAxeAttackRange(6.5f);

		MakePlayerAttackFast(5.9);
	}

	if (!EnforcedSkill) {
		MakePlayerCutAtkIncrease(2.5);
	}
	else if (EnforcedSkill) {

		MakePlayerCutAtkIncrease(4.5);
	}

	if (!bIsSpeedBoostActive)
	{
		StartSpeedBoost();
	}

	PlayWeaponAttackMontage(AxeSkillQMontage, AttackSpeed);

	// 몽타주 종료 이벤트 연결
	UAnimInstance* AnimInstance =
		GetMesh()->GetAnimInstance();

	if (AnimInstance &&
		AxeSkillQMontage &&
		AnimInstance->Montage_IsActive(AxeSkillQMontage))
	{

		FOnMontageEnded EndDelegate;

		EndDelegate.BindUObject(
			this,
			&APlayerCharacter::OnSkillMontageEnded
		);

		AnimInstance->Montage_SetEndDelegate(
			EndDelegate,
			AxeSkillQMontage
		);
	}
	else
	{

		UE_LOG(LogTemp, Warning,
			TEXT("Skill Montage Check Failed"));

		// 몽타주 재생 실패 시 상태 해제
		bIsSkillActive = false;
	}

	GetWorld()->GetTimerManager().SetTimer(
		SkillQTimerHandle,
		this,
		&APlayerCharacter::MakePlayerAttackSpeedStable,
		12.0f,
		false
	);

	GetWorld()->GetTimerManager().SetTimer(
		SkillTimerHandle,
		this,
		&APlayerCharacter::MakePlayerCutAtkStable,
		5.0f,
		false
	);

};
void APlayerCharacter::OnAxeSkillE() {

	CurrentSkillMontage = AxeSkillEMontage;

	if (!bIsSpeedBoostActive)
	{
		StartSpeedBoost();
	}

	bIsSkillActive = true;

	if (!EnforcedSkill) {
		IncreaseAxeAttackRange(5.5f);

		MakePlayerAttackFast(3.8);
	}
	else if (EnforcedSkill) {
		IncreaseAxeAttackRange(6.5f);

		MakePlayerAttackFast(5.9);
	}

	if (!EnforcedSkill) {
		MakePlayerCutAtkIncrease(2.5);
	}
	else if (EnforcedSkill) {

		MakePlayerCutAtkIncrease(4.5);
	}


	PlayWeaponAttackMontage(AxeSkillEMontage, AttackSpeed);

	if (!bIsSpeedBoostActive)
	{
		StartSpeedBoost();
	}

	// 몽타주 종료 이벤트 연결
	UAnimInstance* AnimInstance =
		GetMesh()->GetAnimInstance();

	if (AnimInstance &&
		AxeSkillEMontage &&
		AnimInstance->Montage_IsActive(AxeSkillEMontage))
	{

		FOnMontageEnded EndDelegate;

		EndDelegate.BindUObject(
			this,
			&APlayerCharacter::OnSkillMontageEnded
		);

		AnimInstance->Montage_SetEndDelegate(
			EndDelegate,
			AxeSkillEMontage
		);
	}
	else
	{
		// 몽타주 재생 실패 시 상태 해제
		bIsSkillActive = false;
	}

	GetWorld()->GetTimerManager().SetTimer(
		SkillTimerHandle,
		this,
		&APlayerCharacter::MakePlayerCutAtkStable,
		5.0f,
		false
	);

	GetWorld()->GetTimerManager().SetTimer(
		SkillQTimerHandle,
		this,
		&APlayerCharacter::MakePlayerAttackSpeedStable,
		12.0f,
		false
	);
};
void APlayerCharacter::OnAxeSkillR() {

	CurrentSkillMontage = AxeSkillRMontage;

	if (!bIsSpeedBoostActive)
	{
		StartSpeedBoost();
	}

	bIsSkillActive = true;

	if (!EnforcedSkill) {
		IncreaseAxeAttackRange(7.5f);

		MakePlayerAttackFast(3.8);
	}
	else if (EnforcedSkill) {
		IncreaseAxeAttackRange(8.5f);

		MakePlayerAttackFast(5.9);
	}

	if (!EnforcedSkill) {
		MakePlayerCutAtkIncrease(2.0);
	}
	else if (EnforcedSkill) {

		MakePlayerCutAtkIncrease(4.0);
	}

	PlayWeaponAttackMontage(AxeSkillRMontage, AttackSpeed);

	if (!bIsSpeedBoostActive)
	{
		StartSpeedBoost();
	}

	// 몽타주 종료 이벤트 연결
	UAnimInstance* AnimInstance =
		GetMesh()->GetAnimInstance();

	if (AnimInstance &&
		AxeSkillRMontage &&
		AnimInstance->Montage_IsActive(AxeSkillRMontage))
	{

		FOnMontageEnded EndDelegate;

		EndDelegate.BindUObject(
			this,
			&APlayerCharacter::OnSkillMontageEnded
		);

		AnimInstance->Montage_SetEndDelegate(
			EndDelegate,
			AxeSkillRMontage
		);
	}
	else
	{
		// 몽타주 재생 실패 시 상태 해제
		bIsSkillActive = false;
	}

	GetWorld()->GetTimerManager().SetTimer(
		SkillTimerHandle,
		this,
		&APlayerCharacter::MakePlayerCutAtkStable,
		5.0f,
		false
	);

	GetWorld()->GetTimerManager().SetTimer(
		SkillQTimerHandle,
		this,
		&APlayerCharacter::MakePlayerAttackSpeedStable,
		12.0f,
		false
	);
};
void APlayerCharacter::OnAxeSkillF() {

	CurrentSkillMontage = AxeSkillFMontage;

	if (!bIsSpeedBoostActive)
	{
		StartSpeedBoost();
	}

	bIsSkillActive = true;

	if (!EnforcedSkill) {
		IncreaseAxeAttackRange(7.5f);

		MakePlayerAttackFast(3.8);
	}
	else if (EnforcedSkill) {
		IncreaseAxeAttackRange(8.5f);

		MakePlayerAttackFast(5.9);
	}

	if (!EnforcedSkill) {
		MakePlayerCutAtkIncrease(2.0);
	}
	else if (EnforcedSkill) {

		MakePlayerCutAtkIncrease(4.0);
	}

	PlayWeaponAttackMontage(AxeSkillFMontage, AttackSpeed);

	if (!bIsSpeedBoostActive)
	{
		StartSpeedBoost();
	}

	// 몽타주 종료 이벤트 연결
	UAnimInstance* AnimInstance =
		GetMesh()->GetAnimInstance();

	if (AnimInstance &&
		AxeSkillFMontage &&
		AnimInstance->Montage_IsActive(AxeSkillFMontage))
	{

		FOnMontageEnded EndDelegate;

		EndDelegate.BindUObject(
			this,
			&APlayerCharacter::OnSkillMontageEnded
		);

		AnimInstance->Montage_SetEndDelegate(
			EndDelegate,
			AxeSkillFMontage
		);
	}
	else
	{
		// 몽타주 재생 실패 시 상태 해제
		bIsSkillActive = false;
	}

	GetWorld()->GetTimerManager().SetTimer(
		SkillTimerHandle,
		this,
		&APlayerCharacter::MakePlayerCutAtkStable,
		5.0f,
		false
	);

	GetWorld()->GetTimerManager().SetTimer(
		SkillQTimerHandle,
		this,
		&APlayerCharacter::MakePlayerAttackSpeedStable,
		12.0f,
		false
	);
};

void APlayerCharacter::OnBowAttack() {

	PlayWeaponAttackMontage(BowAttackMontage, AttackSpeed);
};
void APlayerCharacter::OnBowSkillQ() {

	CurrentSkillMontage = BowSkillQMontage;
	bIsSkillActive = true;

	if (!EnforcedSkill) {
		//IncreaseArrowAttackRange(3.5f);

		MakePlayerAttackFast(3.8);
	}
	else if (EnforcedSkill) {
		//IncreaseArrowAttackRange(5.5f);

		MakePlayerAttackFast(5.9);
	}

	if (!EnforcedSkill) {
		MakePlayerStraightAtkIncrease(2.5);
	}
	else if (EnforcedSkill) {

		MakePlayerStraightAtkIncrease(4.5);
	}

	if (!bIsSpeedBoostActive)
	{
		StartSpeedBoost();
	}

	PlayWeaponAttackMontage(BowSkillQMontage, AttackSpeed);

	// 몽타주 종료 이벤트 연결
	UAnimInstance* AnimInstance =
		GetMesh()->GetAnimInstance();

	if (AnimInstance &&
		BowSkillQMontage &&
		AnimInstance->Montage_IsActive(BowSkillQMontage))
	{

		FOnMontageEnded EndDelegate;

		EndDelegate.BindUObject(
			this,
			&APlayerCharacter::OnSkillMontageEnded
		);

		AnimInstance->Montage_SetEndDelegate(
			EndDelegate,
			BowSkillQMontage
		);
	}
	else
	{
		// 몽타주 재생 실패 시 상태 해제
		bIsSkillActive = false;
	}

	GetWorld()->GetTimerManager().SetTimer(
		SkillQTimerHandle,
		this,
		&APlayerCharacter::MakePlayerAttackSpeedStable,
		12.0f,
		false
	);

	GetWorld()->GetTimerManager().SetTimer(
		SkillTimerHandle,
		this,
		&APlayerCharacter::MakePlayerStraightAtkStable,
		5.0f,
		false
	);
};
void APlayerCharacter::OnBowSkillE() {

	CurrentSkillMontage = BowSkillEMontage;
	bIsSkillActive = true;

	if (!EnforcedSkill) {
		//IncreaseArrowAttackRange(3.5f);

		MakePlayerAttackFast(3.8);
	}
	else if (EnforcedSkill) {
		//IncreaseArrowAttackRange(5.5f);

		MakePlayerAttackFast(5.9);
	}

	if (!EnforcedSkill) {
		MakePlayerStraightAtkIncrease(2.5);
	}
	else if (EnforcedSkill) {

		MakePlayerStraightAtkIncrease(4.5);
	}

	PlayWeaponAttackMontage(BowSkillEMontage, AttackSpeed);

	if (!bIsSpeedBoostActive)
	{
		StartSpeedBoost();
	}


	// 몽타주 종료 이벤트 연결
	UAnimInstance* AnimInstance =
		GetMesh()->GetAnimInstance();

	if (AnimInstance &&
		BowSkillEMontage &&
		AnimInstance->Montage_IsActive(BowSkillEMontage))
	{
		FOnMontageEnded EndDelegate;

		EndDelegate.BindUObject(
			this,
			&APlayerCharacter::OnSkillMontageEnded
		);

		AnimInstance->Montage_SetEndDelegate(
			EndDelegate,
			BowSkillEMontage
		);
	}
	else
	{
		// 몽타주 재생 실패 시 상태 해제
		bIsSkillActive = false;
	}

	GetWorld()->GetTimerManager().SetTimer(
		SkillTimerHandle,
		this,
		&APlayerCharacter::MakePlayerStraightAtkStable,
		5.0f,
		false
	);

	GetWorld()->GetTimerManager().SetTimer(
		SkillQTimerHandle,
		this,
		&APlayerCharacter::MakePlayerAttackSpeedStable,
		12.0f,
		false
	);
};
void APlayerCharacter::OnBowSkillR() {

	CurrentSkillMontage = BowSkillRMontage;
	bIsSkillActive = true;

	if (!EnforcedSkill) {
		//IncreaseArrowAttackRange(3.5f);

		MakePlayerAttackFast(3.8);
	}
	else if (EnforcedSkill) {
		//IncreaseArrowAttackRange(5.5f);

		MakePlayerAttackFast(5.9);
	}

	if (!EnforcedSkill) {
		MakePlayerStraightAtkIncrease(2.5);
	}
	else if (EnforcedSkill) {

		MakePlayerStraightAtkIncrease(4.5);
	}

	PlayWeaponAttackMontage(BowSkillRMontage, AttackSpeed);

	if (!bIsSpeedBoostActive)
	{
		StartSpeedBoost();
	}

	// 몽타주 종료 이벤트 연결
	UAnimInstance* AnimInstance =
		GetMesh()->GetAnimInstance();

	if (AnimInstance &&
		BowSkillRMontage &&
		AnimInstance->Montage_IsActive(BowSkillRMontage))
	{

		FOnMontageEnded EndDelegate;

		EndDelegate.BindUObject(
			this,
			&APlayerCharacter::OnSkillMontageEnded
		);

		AnimInstance->Montage_SetEndDelegate(
			EndDelegate,
			BowSkillRMontage
		);
	}
	else
	{
		// 몽타주 재생 실패 시 상태 해제
		bIsSkillActive = false;
	}

	GetWorld()->GetTimerManager().SetTimer(
		SkillTimerHandle,
		this,
		&APlayerCharacter::MakePlayerStraightAtkStable,
		5.0f,
		false
	);

	GetWorld()->GetTimerManager().SetTimer(
		SkillQTimerHandle,
		this,
		&APlayerCharacter::MakePlayerAttackSpeedStable,
		12.0f,
		false
	);
};
void APlayerCharacter::OnBowSkillF() {

	CurrentSkillMontage = BowSkillFMontage;
	bIsSkillActive = true;

	if (!EnforcedSkill) {
		//IncreaseArrowAttackRange(3.5f);

		MakePlayerAttackFast(3.8);
	}
	else if (EnforcedSkill) {
		//IncreaseArrowAttackRange(5.5f);

		MakePlayerAttackFast(5.9);
	}

	if (!EnforcedSkill) {
		MakePlayerStraightAtkIncrease(2.5);
	}
	else if (EnforcedSkill) {

		MakePlayerStraightAtkIncrease(4.5);
	}

	PlayWeaponAttackMontage(BowSkillFMontage, AttackSpeed);

	if (!bIsSpeedBoostActive)
	{
		StartSpeedBoost();
	}

	// 몽타주 종료 이벤트 연결
	UAnimInstance* AnimInstance =
		GetMesh()->GetAnimInstance();

	if (AnimInstance &&
		BowSkillFMontage &&
		AnimInstance->Montage_IsActive(BowSkillFMontage))
	{

		FOnMontageEnded EndDelegate;

		EndDelegate.BindUObject(
			this,
			&APlayerCharacter::OnSkillMontageEnded
		);

		AnimInstance->Montage_SetEndDelegate(
			EndDelegate,
			BowSkillFMontage
		);
	}
	else
	{
		// 몽타주 재생 실패 시 상태 해제
		bIsSkillActive = false;
	}

	GetWorld()->GetTimerManager().SetTimer(
		SkillTimerHandle,
		this,
		&APlayerCharacter::MakePlayerStraightAtkStable,
		5.0f,
		false
	);

	GetWorld()->GetTimerManager().SetTimer(
		SkillQTimerHandle,
		this,
		&APlayerCharacter::MakePlayerAttackSpeedStable,
		12.0f,
		false
	);
};

void APlayerCharacter::OnSniperGunAttack() {

	PlayWeaponAttackMontage(SniperAttackMontage, AttackSpeed);
};
void APlayerCharacter::OnSniperGunSkillQ() {

	CurrentSkillMontage = SniperSkillQMontage;
	bIsSkillActive = true;

	if (!EnforcedSkill) {
		//IncreaseArrowAttackRange(3.5f);

		MakePlayerAttackFast(3.8);
	}
	else if (EnforcedSkill) {
		//IncreaseArrowAttackRange(5.5f);

		MakePlayerAttackFast(5.9);
	}

	if (!EnforcedSkill) {
		MakePlayerRotationAtkIncrease(2.5);
	}
	else if (EnforcedSkill) {

		MakePlayerRotationAtkIncrease(4.5);
	}

	if (!bIsSpeedBoostActive)
	{
		StartSpeedBoost();
	}

	PlayWeaponAttackMontage(SniperSkillQMontage, AttackSpeed);

	// 몽타주 종료 이벤트 연결
	UAnimInstance* AnimInstance =
		GetMesh()->GetAnimInstance();

	if (AnimInstance &&
		SniperSkillQMontage &&
		AnimInstance->Montage_IsActive(SniperSkillQMontage))
	{

		FOnMontageEnded EndDelegate;

		EndDelegate.BindUObject(
			this,
			&APlayerCharacter::OnSkillMontageEnded
		);

		AnimInstance->Montage_SetEndDelegate(
			EndDelegate,
			SniperSkillQMontage
		);
	}
	else
	{
		// 몽타주 재생 실패 시 상태 해제
		bIsSkillActive = false;
	}

	GetWorld()->GetTimerManager().SetTimer(
		SkillQTimerHandle,
		this,
		&APlayerCharacter::MakePlayerAttackSpeedStable,
		15.0f,
		false
	);

	GetWorld()->GetTimerManager().SetTimer(
		SkillTimerHandle,
		this,
		&APlayerCharacter::MakePlayerRotationAtkStable,
		5.0f,
		false
	);

};
void APlayerCharacter::OnSniperGunSkillE() {

	CurrentSkillMontage = SniperSkillEMontage;
	bIsSkillActive = true;

	if (!EnforcedSkill) {
		//IncreaseArrowAttackRange(3.5f);

		MakePlayerAttackFast(3.8);
	}
	else if (EnforcedSkill) {
		//IncreaseArrowAttackRange(5.5f);

		MakePlayerAttackFast(5.9);
	}

	if (!EnforcedSkill) {
		MakePlayerRotationAtkIncrease(2.5);
	}
	else if (EnforcedSkill) {

		MakePlayerRotationAtkIncrease(4.5);
	}

	PlayWeaponAttackMontage(SniperSkillEMontage, AttackSpeed);

	if (!bIsSpeedBoostActive)
	{
		StartSpeedBoost();
	}

	// 몽타주 종료 이벤트 연결
	UAnimInstance* AnimInstance =
		GetMesh()->GetAnimInstance();

	if (AnimInstance &&
		SniperSkillEMontage &&
		AnimInstance->Montage_IsActive(SniperSkillEMontage))
	{

		FOnMontageEnded EndDelegate;

		EndDelegate.BindUObject(
			this,
			&APlayerCharacter::OnSkillMontageEnded
		);

		AnimInstance->Montage_SetEndDelegate(
			EndDelegate,
			SniperSkillEMontage
		);
	}
	else
	{
		// 몽타주 재생 실패 시 상태 해제
		bIsSkillActive = false;
	}

	GetWorld()->GetTimerManager().SetTimer(
		SkillTimerHandle,
		this,
		&APlayerCharacter::MakePlayerRotationAtkStable,
		5.0f,
		false
	);
};
void APlayerCharacter::OnSniperGunSkillR() {

	CurrentSkillMontage = SniperSkillRMontage;
	bIsSkillActive = true;

	if (!EnforcedSkill) {
		//IncreaseArrowAttackRange(3.5f);

		MakePlayerAttackFast(3.8);
	}
	else if (EnforcedSkill) {
		//IncreaseArrowAttackRange(5.5f);

		MakePlayerAttackFast(5.9);
	}

	if (!EnforcedSkill) {
		MakePlayerRotationAtkIncrease(2.5);
	}
	else if (EnforcedSkill) {

		MakePlayerRotationAtkIncrease(4.5);
	}

	PlayWeaponAttackMontage(SniperSkillRMontage, AttackSpeed);

	if (!bIsSpeedBoostActive)
	{
		StartSpeedBoost();
	}

	// 몽타주 종료 이벤트 연결
	UAnimInstance* AnimInstance =
		GetMesh()->GetAnimInstance();

	if (AnimInstance &&
		SniperSkillRMontage &&
		AnimInstance->Montage_IsActive(SniperSkillRMontage))
	{

		FOnMontageEnded EndDelegate;

		EndDelegate.BindUObject(
			this,
			&APlayerCharacter::OnSkillMontageEnded
		);

		AnimInstance->Montage_SetEndDelegate(
			EndDelegate,
			SniperSkillRMontage
		);
	}
	else
	{
		// 몽타주 재생 실패 시 상태 해제
		bIsSkillActive = false;
	}

	GetWorld()->GetTimerManager().SetTimer(
		SkillTimerHandle,
		this,
		&APlayerCharacter::MakePlayerRotationAtkStable,
		5.0f,
		false
	);
};
void APlayerCharacter::OnSniperGunSkillF() {

	CurrentSkillMontage = SniperSkillFMontage;
	bIsSkillActive = true;

	if (!EnforcedSkill) {
		//IncreaseArrowAttackRange(3.5f);

		MakePlayerAttackFast(3.8);
	}
	else if (EnforcedSkill) {
		//IncreaseArrowAttackRange(5.5f);

		MakePlayerAttackFast(5.9);
	}

	if (!EnforcedSkill) {
		MakePlayerRotationAtkIncrease(2.5);
	}
	else if (EnforcedSkill) {

		MakePlayerRotationAtkIncrease(4.5);
	}

	PlayWeaponAttackMontage(SniperSkillFMontage, AttackSpeed);

	if (!bIsSpeedBoostActive)
	{
		StartSpeedBoost();
	}

	// 몽타주 종료 이벤트 연결
	UAnimInstance* AnimInstance =
		GetMesh()->GetAnimInstance();

	if (AnimInstance &&
		SniperSkillFMontage &&
		AnimInstance->Montage_IsActive(SniperSkillFMontage))
	{
		FOnMontageEnded EndDelegate;

		EndDelegate.BindUObject(
			this,
			&APlayerCharacter::OnSkillMontageEnded
		);

		AnimInstance->Montage_SetEndDelegate(
			EndDelegate,
			SniperSkillFMontage
		);
	}
	else
	{
		// 몽타주 재생 실패 시 상태 해제
		bIsSkillActive = false;
	}

	GetWorld()->GetTimerManager().SetTimer(
		SkillTimerHandle,
		this,
		&APlayerCharacter::MakePlayerRotationAtkStable,
		5.0f,
		false
	);
};

void APlayerCharacter::MakePlayerCutAtkIncrease(float Proportion) {

	Temp_CutAtk = Cut_Atk * Proportion;
	
};
void APlayerCharacter::MakePlayerSlashAtkIncrease(float Proportion) {

	Temp_SlashAtk = Slash_Atk * Proportion;
};
void APlayerCharacter::MakePlayerCloseAtkIncrease(float Proportion) {

	Temp_CloseAtk = Close_Atk * Proportion;
};
void APlayerCharacter::MakePlayerStraightAtkIncrease(float Proportion) {

	Temp_StraightAtk = Straight_Atk * Proportion;
};
void APlayerCharacter::MakePlayerRotationAtkIncrease(float Proportion) {

	Temp_RotationPen = Rotation_Pen * Proportion;
};

void APlayerCharacter::MakePlayerRockArmorIncrease(float Proportion) {

	Temp_RockArmor = Rock_Armor * Proportion;
};
void APlayerCharacter::MakePlayerThinFiberIncrease(float Proportion) {

	Temp_ThinFiber = Thin_Fiber * Proportion;
};
void APlayerCharacter::MakePlayerThickFiberIncrease(float Proportion) {

	Temp_ThickFiber = Thick_Fiber * Proportion; 
};
void APlayerCharacter::MakePlayerOrganicArmorIncrease(float Proportion) {

	Temp_OrganicArmor = Organic_Armor * Proportion;
};

void APlayerCharacter::MakePlayerCutAtkStable() {

	Temp_CutAtk = Cut_Atk;
};
void APlayerCharacter::MakePlayerSlashAtkStable() {

	Temp_SlashAtk = Slash_Atk;
};
void APlayerCharacter::MakePlayerCloseAtkStable() {

	Temp_CloseAtk = Close_Atk;
};
void APlayerCharacter::MakePlayerStraightAtkStable() {

	Temp_StraightAtk = Straight_Atk;
};
void APlayerCharacter::MakePlayerRotationAtkStable() {

	Temp_RotationPen = Rotation_Pen;
};

void APlayerCharacter::MakePlayerRockArmorStable() {

	Temp_RockArmor = Rock_Armor;
};
void APlayerCharacter::MakePlayerThinFiberStable() {

	Temp_ThinFiber = Thin_Fiber;
};
void APlayerCharacter::MakePlayerThickFiberStable() {

	Temp_ThickFiber = Thick_Fiber;
};
void APlayerCharacter::MakePlayerOrganicArmorStable() {

	Temp_OrganicArmor = Organic_Armor;
};

void APlayerCharacter::OnHitAnimation() {

	int idx = FMath::RandRange(0, 1);
	FString sName = FString::Printf(TEXT("HitReact%d"), idx);

	auto anim = Cast<UPlayerAnimInstance>(GetMesh()->GetAnimInstance());

	anim->PlayerDamageMontage(*sName);
};
void APlayerCharacter::OnDownAnimation() {

	auto anim = Cast<UPlayerAnimInstance>(GetMesh()->GetAnimInstance());

	anim->PlayerDeathMontage(TEXT("DeathStart"));
};

void APlayerCharacter::DeathEnd() {

}