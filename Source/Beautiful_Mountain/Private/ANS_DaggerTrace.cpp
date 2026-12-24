// Fill out your copyright notice in the Description page of Project Settings.


#include "ANS_DaggerTrace.h"

#include "PlayerCharacter.h"
#include "Components/SkeletalMeshComponent.h"

// NotifyStart 에서는 StartDaggerTrace 를 통해 bIsDaggerTracing = true 가 되게 하고 시작점의 첫 칼날 위치를 소켓 위치로써 지정합니다. 
void UANS_DaggerTrace::NotifyBegin(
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

    Player->StartDaggerTrace();
}

// NotifyTick 에서는 FrameDeltaTime 별로 실행되는 함수로, ANS_NotifyState 로 지정한 체크 구간의 마지막 프레임 직전까지,
// 매 프레임 별로 실행되는 함수입니다. 해당 함수는 CheckDaggerBladeCollision 을 실행해 bHit 여부를 프레임 별로 검사하고, bHit 가 true 이면 맞은
// 액터의 이름을 출력합니다. 

void UANS_DaggerTrace::NotifyTick(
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

    Player->CheckDaggerBladeCollision();
}

// NotifyEnd 는 bIsDaggerTracing = true 가 되게 합니다. 

void UANS_DaggerTrace::NotifyEnd(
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

    Player->StopDaggerTrace();
}