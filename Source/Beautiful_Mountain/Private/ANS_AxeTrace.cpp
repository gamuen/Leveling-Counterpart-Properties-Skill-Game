// Fill out your copyright notice in the Description page of Project Settings.


#include "ANS_AxeTrace.h"
#include "PlayerCharacter.h"
#include "Components/SkeletalMeshComponent.h"

void UANS_AxeTrace::NotifyBegin(
    USkeletalMeshComponent* MeshComp,
    UAnimSequenceBase* Animation,
    float TotalDuration)
{
    Super::NotifyBegin(
        MeshComp,
        Animation,
        TotalDuration
    );

    if (!MeshComp)
    {
        return;
    }

    APlayerCharacter* Player =
        Cast<APlayerCharacter>(MeshComp->GetOwner());

    if (!Player)
    {
        return;
    }

    Player->StartAxeTrace();
}

void UANS_AxeTrace::NotifyTick(
    USkeletalMeshComponent* MeshComp,
    UAnimSequenceBase* Animation,
    float FrameDeltaTime)
{
    Super::NotifyTick(
        MeshComp,
        Animation,
        FrameDeltaTime
    );

    if (!MeshComp)
    {
        return;
    }

    APlayerCharacter* Player =
        Cast<APlayerCharacter>(MeshComp->GetOwner());

    if (!Player)
    {
        return;
    }

    Player->CheckAxeBladeCollision();
}

void UANS_AxeTrace::NotifyEnd(
    USkeletalMeshComponent* MeshComp,
    UAnimSequenceBase* Animation)
{
    Super::NotifyEnd(
        MeshComp,
        Animation
    );

    if (!MeshComp)
    {
        return;
    }

    APlayerCharacter* Player =
        Cast<APlayerCharacter>(MeshComp->GetOwner());

    if (!Player)
    {
        return;
    }

    Player->StopAxeTrace();
}