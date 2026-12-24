// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/GameplayStatics.h"
#include "Animation/AnimInstance.h"

#include "Animation/AnimMontage.h"
#include "InputActionValue.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/Character.h"
#include "PlayerCharacter.generated.h"


UENUM(BlueprintType)
enum class WeaponType :uint8
{

	Dagger,
	Sword,
	Axe,
	Bow,
	SniperGun

};

USTRUCT()
struct FData_ChangeWeapon
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY()
	WeaponType SelectWeapon = WeaponType::Dagger;

};

class UAnimMontage;
class UNiagaraSystem;
class UPlayerStatusWidget;


UCLASS()
class BEAUTIFUL_MOUNTAIN_API APlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties

	APlayerCharacter();

	// 플레이어의 체력 표현용 스탯 변수, 체력/스탯 프로그레스 바를 포함할 위젯 컴포넌트 변수 선언. 

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlayerProperty")
	float HP = 150;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlayerProperty")
	float CurrentHP = 150;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlayerProperty")
	float MaxHP = 150;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float HitDamage;

	// 플레이어 UI 생성
	void CreatePlayerStatusUI();

	// 모든 플레이어 스탯 UI 갱신
	void UpdatePlayerStatusUI();

	// 블루프린트에서 할당할 Widget 클래스
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
	TSubclassOf<UPlayerStatusWidget> PlayerStatusWidgetClass;

	// 실제 화면에 생성된 Widget 객체
	UPROPERTY(Transient)
	TObjectPtr<UPlayerStatusWidget> PlayerStatusWidget;


	FTimerHandle DeathTimerHandle;
	FTimerHandle SkillQTimerHandle;
	FTimerHandle SkillTimerHandle;
	FTimerHandle EnforcedSkillHandle; 

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	bool bIsSkillActive = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	bool EnforcedSkill = false; 

	void ResetSkill();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Effect")
	UParticleSystem* DaggerHitEffect;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Effect")
	UNiagaraSystem* DaggerHitDefaultEffect;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Effect")
	UParticleSystem* SwordHitEffect;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Effect")
	UNiagaraSystem* SwordHitDefaultEffect;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Effect")
	UParticleSystem* AxeHitEffect;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Effect")
	UNiagaraSystem* AxeHitDefaultEffect;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Effect")
	UParticleSystem* ArrowHitEffect;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Effect")
	UNiagaraSystem* ArrowHitDefaultEffect;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Effect")
	UParticleSystem* GunHitEffect;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Effect")
	UNiagaraSystem* GunHitDefaultEffect;


	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sound")
	UAudioComponent* MovementAudioComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* MovementSound;

	void UpdateMovementSound();

	void OnSkillMontageEnded( UAnimMontage* Montage, bool bInterrupted );

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* WindCutSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* SkillSpawnSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* AxeAttackSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* AxeSkillSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* DaggerAttackSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* DaggerSkillSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* SwordAttackSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* SwordSkillSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* ArrowAttackSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* HitSound;


	UPROPERTY()
	TObjectPtr<UAnimMontage> CurrentSkillMontage = nullptr;


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* DaggerSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	bool bHasPlayedDaggerSound = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* SwordSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	bool bHasPlayedSwordSound = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* AxeSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	bool bHasPlayedAxeSound = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* BowSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* SniperGunSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* ArrowHitSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* SniperHitSound;


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlayerProperty")
	bool isDeath = false;

	// 플레이어가 다른 몬스터/플레이어/주변 사물/환경으로 인해 데미지를 받을 때 실행하여 자신의 체력을 낮추게 할 함수 선언. 

	UFUNCTION(BlueprintCallable, Category = "PlayerEvent")
	void OnDamage(float DamageValue);

	UFUNCTION(BlueprintCallable, Category="PlayerEvent")
	void DeathEnd();

	// = 플레이어의 레벨, 남은 경험치 양, 점프 속도, 플레이어의 아머 종류별 방어력들, 공격력의 종류들. =

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlayerProperty")
	float Level = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlayerProperty")
	float CurrentExp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlayerProperty")
	float MaxExp;

	UFUNCTION(BlueprintCallable, Category = "PlayerEvent")
	void LevelUp();

	UPROPERTY(EditAnywhere, Category = "Jump")
	float MyJumpVelocity = 1900.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attack_Stats")
	float AttackSpeed = 1.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Skill")
	bool bIsSpeedBoostActive = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	float BoostedMoveSpeed = 2800.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	float SpeedBoostDuration = 10.0f;

	void StartSpeedBoost();

	void EndSpeedBoost();


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attack_Stats")
	float OriginalMoveSpeed = 1200.0f;

	FTimerHandle SpeedBoostTimerHandle;
	FTimerHandle QuitTimerHandle;

	void QuitGameAfterDeath();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attack_Stats")
	float Temp_AttackSpeed = AttackSpeed;

	// 플레이어의 아머 종류별 방어력들, 공격력의 종류들.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Close_Atk = 13;
	float Temp_CloseAtk = Close_Atk;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Rock_Armor = 13;
	float Temp_RockArmor = Rock_Armor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Slash_Atk = 13;
	float Temp_SlashAtk = Slash_Atk;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Thin_Fiber = 13;
	float Temp_ThinFiber = Thin_Fiber;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Cut_Atk = 13;
	float Temp_CutAtk = Cut_Atk;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Thick_Fiber = 13;
	float Temp_ThickFiber = Thick_Fiber;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Rotation_Pen = 13;
	float Temp_RotationPen = Rotation_Pen;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Organic_Armor = 13;
	float Temp_OrganicArmor = Organic_Armor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Straight_Atk = 13;
	float Temp_StraightAtk = Straight_Atk;


	// 플레이어의 시점이 될 3인칭 카메라를 부착할 SpringArmComponent 변수 선언.

	// USpringArm 성분은 부드럽게 캐릭터의 뒤쪽에서 움직일 수 있는 카메라 효과를 낼 수 있게 만드는 성분입니다. 
	UPROPERTY(VisibleAnywhere, Category = "Camera")
	class USpringArmComponent* springArmComponent;

	// UCameraComponent 를 SpringArm 에 연결해 3인칭 카메라 효과를 낼 수 있습니다. 
	UPROPERTY(VisibleAnywhere, Category = "Camera")
	class UCameraComponent* cameraComponent;

	float springArmTargetLength = 400;

	void UpdateSpringArmLength(float DeltaTime);

	// InputAction Mapping 용 Input Actions 변수들 + 무기 변경 액션 포함.

	void InputActionMove(const struct FInputActionValue& Value);

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Input")
	class UInputMappingContext* inputMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Input")
	class UInputAction* moveAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Input")
	class UInputAction* lookAndTurnAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Input")
	class UInputAction* jumpAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* zoomInOutAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* EnforceSkillAction;

	// 무기 교체를 뜻하는 인풋 액션 변수 선언. 

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* DaggerChangeAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* SwordChangeAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* AxeChangeAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* BowChangeAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* GunChangeAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	WeaponType CurrentPlayerWeapon = WeaponType::Dagger;

	void SelectWeapon(WeaponType Type);

	void TakeDagger();
	void TakeSword();
	void TakeAxe();
	void TakeBow();
	void TakeSniperGun();

	// 특정 무기를 장착하고 있을 때 각 무기 별로 서로 다르게 실행될 스킬 액션 변수들 선언. 

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* QSkillAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* ESkillAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* RSkillAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* FSkillAction;

	// 기본/콤보 공격을 하는 용도의 인풋 액션은 하나의 키인 마우스 왼쪽 키만 사용합니다. 
	// 추가로, 플레이어가 스킬 공격을 할 때 무기에서 방출하는 이펙트와 방출 함수를 무기별로 정의합니다. 

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* AttackAction;

	UPROPERTY(Transient)
	UParticleSystemComponent* ActiveSkillEffectComp;

	// 공격 중 무기 날에서 방출할 파티클
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Effect")
	UParticleSystem* spawnDaggerEffect;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Effect")
	UParticleSystem* spawnSwordEffect;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Effect")
	UParticleSystem* spawnAxeEffect;

	// 공격 중 파티클 방출 및 임의 파티클 객체 정지 함수 선언.
	void SpawnDaggerEffect(bool isAttack);
	void SpawnSwordEffect(bool isAttack);
	void SpawnAxeEffect(bool isAttack);

	void StopSkillEffect();

	// 각 인풋 액션이 실행되었을 때 각 인풋 액션 별로 실행할 함수들을 분리하여 선언.
	// 돌아보기, 점프, 공격, 데미지를 받았을 때, 체력이 0 이 되었을 때 등으로 나뉩니다. 

	void InputActionLookAndTurn(const struct FInputActionValue& Value);
	void InputActionJump(const struct FInputActionValue& Value);

	void InputActionAttack(const struct FInputActionValue& Value);
	void InputActionZoom(const struct FInputActionValue& Value);

	void InputActionDagger(const struct FInputActionValue& Value);
	void InputActionSword(const struct FInputActionValue& Value);
	void InputActionAxe(const struct FInputActionValue& Value);
	void InputActionBow(const struct FInputActionValue& Value);
	void InputActionGun(const struct FInputActionValue& Value);

	void InputActionQSkill(const struct FInputActionValue& Value);
	void InputActionESkill(const struct FInputActionValue& Value);
	void InputActionRSkill(const struct FInputActionValue& Value);
	void InputActionFSkill(const struct FInputActionValue& Value);
	void InputActionEnforceSkill(const struct FInputActionValue& Value);


	// 플레이어의 줌인/줌 아웃 시 출력할 crosshair 위젯 변수 선언. 

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<class UUserWidget> crosshairWidget;


	// 총과 화살과 같이 특정한 투사체를 발사하는 공격을 하는 무기를 사용할 시 실행되는 함수, 근거리 무기를 사용할 때 실행되는 attack 함수 선언.

	void Attack(); // 근거리 무기를 착용 중일 때 attack 인풋 액션이 들어오면 실행되는 함수입니다. 

	// 원거리 무기를 착용 중일 때 attack 인풋 액션이 들어오면 실행되는 함수들의 선언입니다. 
	void FireGun();
	void FireStopGun();

	void FireArrow();
	void FireStopArrow();

	// 총의 머즐 부위에 부착할 소켓 변수, 총의 발사음, 총알이 부딪힐 때 나는 소리 변수, 총을 덮는 메쉬 컴포넌트 변수를 선언.

	UPROPERTY(VisibleAnywhere, Category = "WeaponMesh")
	UStaticMeshComponent* DaggerMeshComp;

	UPROPERTY(VisibleAnywhere, Category = "WeaponMesh")
	UStaticMeshComponent* SwordMeshComp;

	UPROPERTY(VisibleAnywhere, Category = "WeaponMesh")
	UStaticMeshComponent* AxeMeshComp;

	UPROPERTY(VisibleAnywhere, Category = "WeaponMesh")
	class USkeletalMeshComponent* BowMeshComp;

	UPROPERTY(VisibleAnywhere, Category = "WeaponMesh")
	class USkeletalMeshComponent* sniperGunMeshComp;

	// 플레이어가 각 무기 별로 기본 공격/콤보 공격 동작을 할 때 특정 상황에 맞는 애니메이션을 재생시키며 해당하는 특정 노티파이를 활성화시키는 조건문을 실행하는 함수 선언. 

	UFUNCTION()
	void MakePlayerAttackFast(float atkSpeed);
	void MakePlayerAttackSpeedStable();

	void MakePlayerCutAtkIncrease(float Proportion);
	void MakePlayerSlashAtkIncrease(float Proportion);
	void MakePlayerCloseAtkIncrease(float Proportion);
	void MakePlayerStraightAtkIncrease(float Proportion);
	void MakePlayerRotationAtkIncrease(float Proportion);

	void MakePlayerCutAtkStable();
	void MakePlayerSlashAtkStable();
	void MakePlayerCloseAtkStable();
	void MakePlayerStraightAtkStable();
	void MakePlayerRotationAtkStable();

	void MakePlayerRockArmorIncrease(float Proportion);
	void MakePlayerThinFiberIncrease(float Proportion);
	void MakePlayerThickFiberIncrease(float Proportion);
	void MakePlayerOrganicArmorIncrease(float Proportion);

	void MakePlayerRockArmorStable();
	void MakePlayerThinFiberStable();
	void MakePlayerThickFiberStable();
	void MakePlayerOrganicArmorStable();

	UFUNCTION()
	void OnDaggerAttack();
	void OnDaggerSkillQ();
	void OnDaggerSkillE();
	void OnDaggerSkillR();
	void OnDaggerSkillF();

	UFUNCTION()
	void OnSwordAttack();
	void OnSwordSkillQ();
	void OnSwordSkillE();
	void OnSwordSkillR();
	void OnSwordSkillF();

	UFUNCTION()
	void OnAxeAttack();
	void OnAxeSkillQ();
	void OnAxeSkillE();
	void OnAxeSkillR();
	void OnAxeSkillF();

	UFUNCTION()
	void OnBowAttack();
	void OnBowSkillQ();
	void OnBowSkillE();
	void OnBowSkillR();
	void OnBowSkillF();

	UFUNCTION()
	void OnSniperGunAttack();
	void OnSniperGunSkillQ();
	void OnSniperGunSkillE();
	void OnSniperGunSkillR();
	void OnSniperGunSkillF();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Animation")
	TObjectPtr<UAnimMontage> DaggerAttackMontage = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Animation")
	TObjectPtr<UAnimMontage> DaggerSkillQMontage = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Animation")
	TObjectPtr<UAnimMontage> DaggerSkillEMontage = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Animation")
	TObjectPtr<UAnimMontage> DaggerSkillRMontage = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Animation")
	TObjectPtr<UAnimMontage> DaggerSkillFMontage = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Animation")
	TObjectPtr<UAnimMontage> SwordAttackMontage = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Animation")
	TObjectPtr<UAnimMontage> SwordSkillQMontage = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Animation")
	TObjectPtr<UAnimMontage> SwordSkillEMontage = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Animation")
	TObjectPtr<UAnimMontage> SwordSkillRMontage = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Animation")
	TObjectPtr<UAnimMontage> SwordSkillFMontage = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Animation")
	TObjectPtr<UAnimMontage> AxeAttackMontage = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Animation")
	TObjectPtr<UAnimMontage> AxeSkillQMontage = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Animation")
	TObjectPtr<UAnimMontage> AxeSkillEMontage = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Animation")
	TObjectPtr<UAnimMontage> AxeSkillRMontage = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Animation")
	TObjectPtr<UAnimMontage> AxeSkillFMontage = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Animation")
	TObjectPtr<UAnimMontage> BowAttackMontage = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Animation")
	TObjectPtr<UAnimMontage> BowSkillQMontage = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Animation")
	TObjectPtr<UAnimMontage> BowSkillEMontage = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Animation")
	TObjectPtr<UAnimMontage> BowSkillRMontage = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Animation")
	TObjectPtr<UAnimMontage> BowSkillFMontage = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Animation")
	TObjectPtr<UAnimMontage> SniperAttackMontage = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Animation")
	TObjectPtr<UAnimMontage> SniperSkillQMontage = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Animation")
	TObjectPtr<UAnimMontage> SniperSkillEMontage = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Animation")
	TObjectPtr<UAnimMontage> SniperSkillRMontage = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Animation")
	TObjectPtr<UAnimMontage> SniperSkillFMontage = nullptr;

	// 기본 공격 애니메이션 재생 시 반복 재생이 되지 않게 만드는 함수입니다. 

	void PlayWeaponAttackMontage(UAnimMontage* AttackMontage, float PlaySpeed);

	// 플레이어가 다른 몬스터/플레이어의 공격에 맞았을 때 재생할 애니메이션을 맞은 공격의 타입에 따라 다른 형태로 재생시키는 함수 선언. 

	UFUNCTION()
	void OnHitAnimation();

	UFUNCTION()
	void OnDownAnimation();

	// 총을 선택하고 공격을 실행했을 때 작용되는 음량 효과입니다. 

	UPROPERTY(EditDefaultsOnly, Category = "WeaponClass")
	TSubclassOf<class ASniperBullet> SniperClass;

	UPROPERTY(EditDefaultsOnly, Category = "Sound")
	class USoundBase* bomSound;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="GunMuzzle")
	class UNiagaraComponent* gunMuzzleComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "BowCenter")
	class UNiagaraComponent* BowCenterComp;

	UPROPERTY(EditDefaultsOnly, Category = "WeaponClass")
	TSubclassOf<class AArrow> ArrowClass;

	UPROPERTY(EditDefaultsOnly, Category = "Sound")
	class USoundBase* ShotSound;

	// 도끼, 검, 단검의 블레이드 위치를 반환해주는 함수, 검날의 위치에 충돌한 액터들을 찾아 해당 액터에 대한 특정 수행을 하는 함수 정의. 


	// 도끼 검날의 월드 위치 반환
	FVector GetAxeBladeLocation() const;

	// 검날의 충돌 검사
	void CheckAxeBladeCollision();

	UPROPERTY(EditAnywhere, Category = "Axe")
	float AxeTraceRadius = 30.0f;

	// 도끼 공격 판정 시작
	UFUNCTION(BlueprintCallable, Category = "Combat|Axe")
	void StartAxeTrace();

	// 도끼 공격 판정 종료
	UFUNCTION(BlueprintCallable, Category = "Combat|Axe")
	void StopAxeTrace();

	// 도끼 공격 판정 활성화 여부
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat|Axe")
	bool bIsAxeTracing = false;

	// 도끼 검날의 이전 프레임 위치
	FVector PreviousAxeBladeLocation = FVector::ZeroVector;

	// 한 번의 도끼 공격에서 이미 타격한 액터 목록
	TSet<TObjectPtr<AActor>> HitActorsThisSwingByAxe;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat|Range")
	float DaggerTraceRangeMultiplier = 1.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat|Range")
	float AxeTraceRangeMultiplier = 1.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat|Range")
	float SwordTraceRangeMultiplier = 1.0f;

	UFUNCTION(BlueprintCallable, Category = "Combat|Range")
	void IncreaseDaggerAttackRange(float M);

	UFUNCTION(BlueprintCallable, Category = "Combat|Range")
	void ResetDaggerAttackRange();


	UFUNCTION(BlueprintCallable, Category = "Combat|Range")
	void IncreaseAxeAttackRange(float M);

	UFUNCTION(BlueprintCallable, Category = "Combat|Range")
	void ResetAxeAttackRange();


	UFUNCTION(BlueprintCallable, Category = "Combat|Range")
	void IncreaseSwordAttackRange(float M);

	UFUNCTION(BlueprintCallable, Category = "Combat|Range")
	void ResetSwordAttackRange();


	// 장검 검날의 월드 위치 반환
	FVector GetSwordBladeLocation() const;

	// 검날의 충돌 검사
	void CheckSwordBladeCollision();

	UPROPERTY(EditAnywhere, Category = "Sword")
	float SwordTraceRadius = 30.0f;

	// 장검 공격 판정 시작
	UFUNCTION(BlueprintCallable, Category = "Combat|Sword")
	void StartSwordTrace();

	// 장검 공격 판정 종료
	UFUNCTION(BlueprintCallable, Category = "Combat|Sword")
	void StopSwordTrace();

	// 장검 공격 판정 활성화 여부
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat|Sword")
	bool bIsSwordTracing = false;

	// 장검 검날의 이전 프레임 위치
	FVector PreviousSwordBladeLocation = FVector::ZeroVector;

	// 한 번의 장검 공격에서 이미 타격한 액터 목록
	TSet<TObjectPtr<AActor>> HitActorsThisSwingBySword;


	// 단검 검날의 월드 위치 반환
	FVector GetDaggerBladeLocation() const;

	// 단검 검날의 충돌 검사
	void CheckDaggerBladeCollision();

	UPROPERTY(EditAnywhere, Category = "Dagger")
	float DaggerTraceRadius = 25.0f;

	// 단검 공격 판정 시작
	UFUNCTION(BlueprintCallable, Category = "Combat|Dagger")
	void StartDaggerTrace();

	// 단검 공격 판정 종료
	UFUNCTION(BlueprintCallable, Category = "Combat|Dagger")
	void StopDaggerTrace();

	// 단검 공격 판정 활성화 여부
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat|Dagger")
	bool bIsDaggerTracing = false;

	// 단검 검날의 이전 프레임 위치
	FVector PreviousDaggerBladeLocation = FVector::ZeroVector;

	// 한 번의 단검 공격에서 이미 타격한 액터 목록
	TSet<TObjectPtr<AActor>> HitActorsThisSwingByDagger;


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
