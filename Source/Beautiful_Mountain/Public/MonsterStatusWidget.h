// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MonsterStatusWidget.generated.h"

/**
 * 
 */

class UProgressBar;
class UTextBlock;

UCLASS()
class BEAUTIFUL_MOUNTAIN_API UMonsterStatusWidget : public UUserWidget
{
	GENERATED_BODY()

public:

    // 몬스터의 모든 스탯 갱신
    void UpdateStats(
        int32 Level,
        float CurrentHP,
        float MaxHP,
        float AttackPower, float damage
    );

    // 체력 갱신
    void UpdateHP(
        float CurrentHP,
        float MaxHP
    );

    // 레벨 갱신
    void UpdateLevel(int32 Level);

    // 공격력 갱신
    void UpdateAttackPower(float AttackPower);

    void UpdateDamage(float damage);

protected:

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UProgressBar> ProgressBar_HP;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> Text_HP;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> Text_Level;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> Text_AttackPower;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> Text_Damage;
	
};
