// Fill out your copyright notice in the Description page of Project Settings.


#include "MonsterStatusWidget.h"

#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

void UMonsterStatusWidget::UpdateStats(
    int32 Level,
    float CurrentHP,
    float MaxHP,
    float AttackPower,
    float Damage)
{
    UpdateLevel(Level);

    UpdateHP(CurrentHP, MaxHP);

    UpdateAttackPower(AttackPower);

    UpdateDamage(Damage);
}

void UMonsterStatusWidget::UpdateHP(
    float CurrentHP,
    float MaxHP)
{
    const float HPPercent = MaxHP > 0.0f
        ? FMath::Clamp(
            CurrentHP / MaxHP,
            0.0f,
            1.0f
        )
        : 0.0f;

    // 체력바 갱신
    if (IsValid(ProgressBar_HP))
    {
        ProgressBar_HP->SetPercent(HPPercent);
    }

    // 체력 수치 갱신
    if (IsValid(Text_HP))
    {
        Text_HP->SetText(
            FText::FromString(
                FString::Printf(
                    TEXT("%.0f / %.0f"),
                    FMath::Max(0.0f, CurrentHP),
                    MaxHP
                )
            )
        );
    }
}

void UMonsterStatusWidget::UpdateLevel(int32 Level)
{
    if (IsValid(Text_Level))
    {
        Text_Level->SetText(
            FText::FromString(
                FString::Printf(
                    TEXT("Lv. %d"),
                    Level
                )
            )
        );
    }
}

void UMonsterStatusWidget::UpdateAttackPower(
    float AttackPower)
{
    if (IsValid(Text_AttackPower))
    {
        Text_AttackPower->SetText(
            FText::FromString(
                FString::Printf(
                    TEXT("ATK %.1f"),
                    AttackPower
                )
            )
        );
    }
}

void UMonsterStatusWidget::UpdateDamage(float damage) {

    if (IsValid(Text_Damage))
    {
        Text_Damage->SetText(
            FText::FromString(
                FString::Printf(
                    TEXT("Damage: %.1f !"),
                    damage
                )
            )
        );
    }



}