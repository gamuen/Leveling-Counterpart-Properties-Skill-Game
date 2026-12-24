// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerStatusWidget.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

void UPlayerStatusWidget::UpdateHP(
    float CurrentHP,
    float MaxHP)
{
    // 현재 체력의 비율 계산
    const float HPPercent = MaxHP > 0.0f
        ? FMath::Clamp(CurrentHP / MaxHP, 0.0f, 1.0f)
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
            FText::Format(
                FText::FromString(TEXT("{0} / {1}")),
                FText::AsNumber(FMath::RoundToInt(CurrentHP)),
                FText::AsNumber(FMath::RoundToInt(MaxHP))
            )
        );
    }
}

void UPlayerStatusWidget::UpdateLevel(int32 Level)
{
    if (IsValid(Text_Level))
    {
        Text_Level->SetText(
            FText::AsNumber(Level)
        );
    }
}

void UPlayerStatusWidget::UpdateExp(
    float CurrentExp,
    float MaxExp)
{
    // 현재 경험치의 비율 계산
    const float ExpPercent = MaxExp > 0.0f
        ? FMath::Clamp(CurrentExp / MaxExp, 0.0f, 1.0f)
        : 0.0f;

    // 경험치바 갱신
    if (IsValid(ProgressBar_Exp))
    {
        ProgressBar_Exp->SetPercent(ExpPercent);
    }

    // 경험치 수치 갱신
    if (IsValid(Text_Exp))
    {
        Text_Exp->SetText(
            FText::Format(
                FText::FromString(TEXT("{0} / {1}")),
                FText::AsNumber(FMath::RoundToInt(CurrentExp)),
                FText::AsNumber(FMath::RoundToInt(MaxExp))
            )
        );
    }

    // 경험치 퍼센트 갱신
    if (IsValid(Text_ExpPercent))
    {
        Text_ExpPercent->SetText(
            FText::FromString(
                FString::Printf(
                    TEXT("%.1f%%"),
                    ExpPercent * 100.0f
                )
            )
        );
    }
}
