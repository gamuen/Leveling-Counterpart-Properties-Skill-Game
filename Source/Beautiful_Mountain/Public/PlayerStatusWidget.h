// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PlayerStatusWidget.generated.h"

/**
 * 
 */

class UProgressBar;
class UTextBlock;

UCLASS()
class BEAUTIFUL_MOUNTAIN_API UPlayerStatusWidget : public UUserWidget
{
	GENERATED_BODY()

public:

    // 체력 UI 갱신
    void UpdateHP(float CurrentHP, float MaxHP);

    // 레벨 UI 갱신
    void UpdateLevel(int32 Level);

    // 경험치 UI 갱신
    void UpdateExp(float CurrentExp, float MaxExp);

protected:

    // 체력바
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UProgressBar> ProgressBar_HP;

    // 현재 체력 / 최대 체력
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> Text_HP;

    // 플레이어 레벨
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> Text_Level;

    // 경험치바
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UProgressBar> ProgressBar_Exp;

    // 현재 경험치 / 필요 경험치
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> Text_Exp;

    // 경험치 퍼센트
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> Text_ExpPercent;
	
};
