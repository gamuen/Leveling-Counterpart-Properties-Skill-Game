// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "MonsterAI.h"
#include "MonsterAnim.generated.h"

/**
 * 
 */

UCLASS()
class BEAUTIFUL_MOUNTAIN_API UMonsterAnim : public UAnimInstance
{
	GENERATED_BODY()

public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AI")
	MonsterState aiState;


	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AI")
	bool isAttack = false;


	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "AI")
	bool isDeath = false;

	UFUNCTION(BlueprintCallable, Category = "AnimEvent")
	void OnEndAttackNotify();


	UFUNCTION(BlueprintImplementableEvent, Category = "AnimEvent")
	void PlayDamageMontage(FName sectionName);


	UFUNCTION(BlueprintImplementableEvent, Category = "AnimEvent")
	void PlayDeathMontage(FName sectionName);
	
};
