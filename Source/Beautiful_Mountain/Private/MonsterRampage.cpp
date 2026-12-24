// Fill out your copyright notice in the Description page of Project Settings.


#include "MonsterRampage.h"

#include "MonsterAI.h"
#include "MonsterAnim.h"
#include "Monster.h"

AMonsterRampage::AMonsterRampage() {

	PrimaryActorTick.bCanEverTick = true;

	ConstructorHelpers::FObjectFinder<USkeletalMesh> tempMesh(TEXT("/Script/Engine.SkeletalMesh'/Game/ParagonRampage/Characters/Heroes/Rampage/Meshes/Rampage.Rampage'"));

	if (tempMesh.Succeeded()) {

		GetMesh()->SetSkeletalMesh(tempMesh.Object);

		GetMesh()->SetRelativeLocationAndRotation(FVector(0, 0, -88), FRotator(0, -90, 0));

		GetMesh()->SetRelativeScale3D(FVector(0.84f));
	}


}

void AMonsterRampage::BeginPlay() {


	Super::BeginPlay();

}