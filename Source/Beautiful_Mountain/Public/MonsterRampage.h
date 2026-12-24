// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Monster.h"
#include "MonsterRampage.generated.h"

/**
 * 
 */
UCLASS()
class BEAUTIFUL_MOUNTAIN_API AMonsterRampage : public AMonster
{
	GENERATED_BODY()

public:

	AMonsterRampage();

	void BeginPlay() override;
	
};
