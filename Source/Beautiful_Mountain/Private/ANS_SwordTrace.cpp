// Fill out your copyright notice in the Description page of Project Settings.


#include "ANS_SwordTrace.h"
#include "PlayerCharacter.h"
#include "Components/SkeletalMeshComponent.h"

void UANS_SwordTrace::NotifyBegin(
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

    Player->StartSwordTrace();
}

void UANS_SwordTrace::NotifyTick(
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

    Player->CheckSwordBladeCollision();
}

void UANS_SwordTrace::NotifyEnd(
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

    Player->StopSwordTrace();
}