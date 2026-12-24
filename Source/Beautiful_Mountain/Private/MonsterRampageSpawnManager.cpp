// Fill out your copyright notice in the Description page of Project Settings.


#include "MonsterRampageSpawnManager.h"

#include "Monster.h"
#include "PlayerCharacter.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AMonsterRampageSpawnManager::AMonsterRampageSpawnManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AMonsterRampageSpawnManager::BeginPlay()
{
	Super::BeginPlay();

	float spawnTime = FMath::RandRange(minSpawnTime, maxSpawnTime);

	TArray<AActor*> allActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AActor::StaticClass(), allActors);

	// 모든 액터의 이름에 BP_MonsterRampageSpawnPoint가 포함되어 있는지 확인해.

	// 조건에 부합하는 액터를 monsterSpawnPoints 배열에 추가하는 거야.

	for (AActor* spawnPoint : allActors)
	{
		if (IsValid(spawnPoint) &&
			spawnPoint->GetName().Contains(
				TEXT("BP_MonsterRampageSpawnPoint")))
		{
			monsterSpawnPoints.Add(spawnPoint);

			// 해당 스폰 포인트의 몬스터 수 초기화
			spawnPointMonsterCount.Add(spawnPoint, 0);
		}
	}

	GetWorld()->GetTimerManager().SetTimer(timerHandle, this, &AMonsterRampageSpawnManager::SpawnMonster, spawnTime);
	
}

// Called every frame
void AMonsterRampageSpawnManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AMonsterRampageSpawnManager::SpawnMonster(){

    // 스폰 포인트가 없다면 종료
    if (monsterSpawnPoints.Num() == 0 || monsterCollection.Num() == 0)
    {
        return;
    }
    APlayerCharacter* player =
        Cast<APlayerCharacter>(
            UGameplayStatics::GetPlayerCharacter(GetWorld(), 0)
        );

    if (!IsValid(player))
    {
        return;
    }

    // 플레이어의 현재 Level 가져오기
    float playerLevel = player->Level;

    // 몬스터 Level 결정
    float monsterLevel = 1.0f;

    float randomValue = FMath::FRand();

    // 30% 확률로 플레이어보다 3레벨 높은 몬스터 생성
    if (randomValue <= 0.3f && playerLevel >= 6.0f)
    {
        monsterLevel = playerLevel + 4.0f;
    }
    // 15 % 확률로 6레벨 높은 몬스터 생성
    else if ( 0.3f < randomValue && randomValue <= 0.45f && playerLevel >= 10.0f)
    {
        monsterLevel = playerLevel + 7.0f;
    }  // 10 % 확률로 10레벨 높은 몬스터 생성
    else if (0.45f < randomValue && randomValue <= 0.55f && playerLevel >= 15.0f ) {
    
        monsterLevel = playerLevel + 10.0f;
    
    }
    else if (0.55f < randomValue && randomValue <= 0.95f && playerLevel >= 2) {
    
        monsterLevel = playerLevel - 1.0f;
    
    }
    else if (0.95f < randomValue && playerLevel >= 20) {
    
        monsterLevel = playerLevel + 16.0f;
    
    }

    float randomValue1 = FMath::FRand();

    float randomValue2 = FMath::FRand();
    

    // 스폰 가능한 포인트 목록
    TArray<AActor*> availableSpawnPoints;

    for (AActor* spawnPoint : monsterSpawnPoints)
    {
        if (!IsValid(spawnPoint))
        {
            continue;
        }

        int32* currentCount =
            spawnPointMonsterCount.Find(spawnPoint);

        if (currentCount &&
            *currentCount < maxMonsterPerSpawnPoint)
        {
            availableSpawnPoints.Add(spawnPoint);
        }
    }

    // 모든 스폰 포인트가 최대치에 도달했다면 생성하지 않음
    if (availableSpawnPoints.Num() == 0)
    {
        return;
    }

    // 랜덤 몬스터 선택
    int32 monCnt = FMath::RandRange(
        0,
        monsterCollection.Num() - 1
    );

    // 스폰 가능한 위치 중 랜덤 선택
    int32 spnCnt = FMath::RandRange(
        0,
        availableSpawnPoints.Num() - 1
    );

    AActor* selectedSpawnPoint =
        availableSpawnPoints[spnCnt];

    // 몬스터 생성
    AMonster* spawnedMonster =
        GetWorld()->SpawnActor<AMonster>(
            monsterCollection[monCnt],
            selectedSpawnPoint->GetActorLocation(),
            selectedSpawnPoint->GetActorRotation()
        );

    // 몬스터 생성에 성공하면 자신의 스폰 포인트를 지정해둡니다. 이 정보를 전송함으로써 자신이 삭제되었는지 아닌지를 스폰 포인트 객체에 전송가능하게 됩니다. 
    // 이는 스폰 포인트 객체가 현재 자신이 갖고 있는 살아 있는 몬스터 액터가 몇 기인지를 파악하게 해 주어 몬스터 액터가 최대 스폰 가능 수보다 줄어들면
    // 자동으로 더 생성하게 합니다. 
    if (spawnedMonster)
    {
        spawnedMonster->SetMonsterLevel(monsterLevel);

        spawnedMonster->InitializeMonster(monsterLevel);

        // 30% 확률로 체력이 7배 높은 희귀 몬스터가 생성됩니다. 
        if (randomValue <= 0.3f && playerLevel >= 6.0f)
        {
            spawnedMonster->hp *= 7.0f;
            spawnedMonster->MaxHP *= 7.0f;
            spawnedMonster->Size = 2.5f;

            spawnedMonster->attackRange = 400;

            spawnedMonster->Close_Atk *= 2.0f;
            spawnedMonster->Slash_Atk *= 2.0f;
            spawnedMonster->Cut_Atk *= 2.0f;
            spawnedMonster->Straight_Atk *= 2.0f;
            spawnedMonster->Rotation_Pen *= 2.0f;

            spawnedMonster->UpdateMonsterStatusUI(0);

        }
        // 15 % 확률로 체력이 15배 높은 족장급 몬스터가 생성됩니다. 
        else if (0.3f < randomValue && randomValue <= 0.45f && playerLevel >= 10.0f)
        {
            spawnedMonster->hp *= 15.0f;
            spawnedMonster->MaxHP *= 15.0f;
            spawnedMonster->Size = 4.0f;

            spawnedMonster->attackRange = 600;

            spawnedMonster->Close_Atk *= 3.0f;
            spawnedMonster->Slash_Atk *= 3.0f;
            spawnedMonster->Cut_Atk *= 3.0f;
            spawnedMonster->Straight_Atk *= 3.0f;
            spawnedMonster->Rotation_Pen *= 3.0f;

            spawnedMonster->UpdateMonsterStatusUI(0);

        }  // 10 % 확률로 체력이 25배 높은 대장급 몬스터가 생성됩니다. 
        else if (0.45f < randomValue && randomValue <= 0.55f && playerLevel >= 15.0f) {

            spawnedMonster->hp *= 25.0f;
            spawnedMonster->MaxHP *= 25.0f;
            spawnedMonster->Size = 6.5f;

            spawnedMonster->attackRange = 1150;

            spawnedMonster->Close_Atk *= 3.3f;
            spawnedMonster->Slash_Atk *= 3.3f;
            spawnedMonster->Cut_Atk *= 3.3f;
            spawnedMonster->Straight_Atk *= 3.3f;
            spawnedMonster->Rotation_Pen *= 3.3f;

            spawnedMonster->UpdateMonsterStatusUI(0);


        } // 45% 확률로 가장 약한 몬스터가 생성됩니다. 
        else if (0.55f < randomValue && randomValue < 0.90f && playerLevel >= 2) {

            spawnedMonster->hp *= 1.0f;
            spawnedMonster->MaxHP *= 1.0f;

        } // 10 % 확률로 체력이 70배 높은 보스급 몬스터가 생성됩니다. 
        else if (0.90f <= randomValue && playerLevel >= 20) {

            spawnedMonster->hp *= 70.0f;
            spawnedMonster->MaxHP *= 70.0f;
            spawnedMonster->Size = 11.5f; 

            spawnedMonster->attackRange = 1900;

            spawnedMonster->Close_Atk *= 3.7f;
            spawnedMonster->Slash_Atk *= 3.7f;
            spawnedMonster->Cut_Atk *= 3.7f;
            spawnedMonster->Straight_Atk *= 3.7f;
            spawnedMonster->Rotation_Pen *= 3.7f;

            spawnedMonster->UpdateMonsterStatusUI(0);

        }

        spawnedMonster->SetMonsterSize();

        // 20% 확률로 공격 특성 1이 2.5배 높은 몬스터가 생성됩니다. 
        if (randomValue1 <= 0.2f && playerLevel >= 10.0f)
        {
            spawnedMonster->Close_Atk *= 2.0f;

            spawnedMonster->UpdateMonsterStatusUI(0);
        }
        // 20% 확률로 공격 특성 2이 2.5배 높은 몬스터가 생성됩니다. 
        else if (0.2f < randomValue1 && randomValue1 <= 0.4f && playerLevel >= 10.0f)
        {
            spawnedMonster->Slash_Atk *= 2.0f;

            spawnedMonster->UpdateMonsterStatusUI(0);

        }
        // 20% 확률로 공격 특성 3이 2.5배 높은 몬스터가 생성됩니다. 
        else if (0.4f < randomValue1 && randomValue1 <= 0.6f && playerLevel >= 10.0f) {

            spawnedMonster->Cut_Atk *= 2.0f;
            spawnedMonster->UpdateMonsterStatusUI(0);

        }
        // 20% 확률로 공격 특성 4이 2.5배 높은 몬스터가 생성됩니다. 
        else if (0.6f < randomValue1 && randomValue1 <= 0.8f && playerLevel >= 10.0f) {
        
            spawnedMonster->Straight_Atk *= 2.0f;
            spawnedMonster->UpdateMonsterStatusUI(0);
        }
        // 20% 확률로 공격 특성 5가 2.5배 높은 몬스터가 생성됩니다. 
        else if (0.8f < randomValue1 && randomValue1 <= 1.0f && playerLevel >= 10.0f) {

            spawnedMonster->Rotation_Pen *= 2.0f;
            spawnedMonster->UpdateMonsterStatusUI(0);
        }

        // 25% 확률로 방어 특성 1이 3.0~최대 15배까지 높은 몬스터가 생성됩니다. 
        if (randomValue2 <= 0.25f && playerLevel >= 10.0f)
        {
            spawnedMonster->ArmorType = TEXT("Rock_Armor");
            spawnedMonster->Thin_Fiber /= 1.5f;
            spawnedMonster->Thick_Fiber /= 1.5f;
            spawnedMonster->Organic_Armor /= 1.5f;

            if (randomValue2 <= 0.1f) {
                spawnedMonster->Rock_Armor *= 3.0f;
            }
            else if ( 0.1f < randomValue2 && randomValue2 <= 0.15f) {
                spawnedMonster->Rock_Armor *= 5.5f;
            }
            else if (0.15f < randomValue2 && randomValue2 <= 0.2f) {
                spawnedMonster->Rock_Armor *= 10.0f;
            }
            else if (0.2f < randomValue2 && randomValue2 <= 0.25f){
                spawnedMonster->Rock_Armor *= 15.5f;
            }

            spawnedMonster->UpdateMonsterStatusUI(0);
        }
        // 25% 확률로 방어 특성 2가 3.0~최대 15배까지 높은 몬스터가 생성됩니다. 
        else if (0.25f < randomValue2 && randomValue2 <= 0.5f && playerLevel >= 18.0f)
        {
            spawnedMonster->ArmorType = TEXT("Thin_Fiber");
            spawnedMonster->Rock_Armor /= 1.5f;
            spawnedMonster->Thick_Fiber /= 1.5f;
            spawnedMonster->Organic_Armor /= 1.5f;

            if (0.25 < randomValue2 && randomValue2 <= 0.35f) {
                spawnedMonster->Thin_Fiber *= 3.0f;
            }
            else if (0.35f < randomValue2 && randomValue2 <= 0.4f) {
                spawnedMonster->Thin_Fiber *= 5.5f;
            }
            else if (0.4f < randomValue2 && randomValue2 <= 0.45f) {
                spawnedMonster->Thin_Fiber *= 10.0f;
            }
            else if (0.45f < randomValue2 && randomValue2 <= 0.5f) {
                spawnedMonster->Thin_Fiber *= 15.5f;
            }

            spawnedMonster->UpdateMonsterStatusUI(0);

        }
        // 25% 확률로 방어 특성 3이 3.0~최대 15배까지 높은 몬스터가 생성됩니다. 
        else if (0.5f < randomValue2 && randomValue2 <= 0.75f && playerLevel >= 27.0f) {

            spawnedMonster->ArmorType = TEXT("Thick_Fiber");
            spawnedMonster->Rock_Armor /= 1.5f;
            spawnedMonster->Thin_Fiber /= 1.5f;
            spawnedMonster->Organic_Armor /= 1.5f;

            if (0.5 < randomValue2 && randomValue2 <= 0.6f) {
                spawnedMonster->Thick_Fiber *= 3.0f;
            }
            else if (0.6f < randomValue2 && randomValue2 <= 0.65f) {
                spawnedMonster->Thick_Fiber *= 5.5f;
            }
            else if (0.65f < randomValue2 && randomValue2 <= 0.7f) {
                spawnedMonster->Thick_Fiber *= 10.0f;
            }
            else if (0.7f < randomValue2 && randomValue2 <= 0.75f) {
                spawnedMonster->Thick_Fiber *= 15.5f;
            }

            spawnedMonster->UpdateMonsterStatusUI(0);

        } 
        // 25% 확률로 방어 특성 4가 3.0~최대 15배까지 높은 몬스터가 생성됩니다. 
        else if (0.75f < randomValue2 && randomValue2 <= 1.0f && playerLevel >= 40.0f) {

            spawnedMonster->ArmorType = TEXT("Organic_Armor");
            spawnedMonster->Rock_Armor /= 1.5f;
            spawnedMonster->Thick_Fiber /= 1.5f;
            spawnedMonster->Thin_Fiber /= 1.5f;

            if (0.75 < randomValue2 && randomValue2 <= 0.85f) {
                spawnedMonster->Organic_Armor *= 3.0f;
            }
            else if (0.85f < randomValue2 && randomValue2 <= 0.9f) {
                spawnedMonster->Organic_Armor *= 5.5f;
            }
            else if (0.9f < randomValue2 && randomValue2 <= 0.95f) {
                spawnedMonster->Organic_Armor *= 10.0f;
            }
            else if (0.95f < randomValue2 && randomValue2 <= 1.0f) {
                spawnedMonster->Organic_Armor *= 15.5f;
            }

            spawnedMonster->UpdateMonsterStatusUI(0);

        }


        spawnPointMonsterCount[selectedSpawnPoint]++;

        spawnedMonster->SetMySpawnPoint(selectedSpawnPoint);
    }

    // 다음 몬스터 생성 시간 설정
    float spawnTime = FMath::RandRange(
        minSpawnTime,
        maxSpawnTime
    );

    GetWorld()->GetTimerManager().SetTimer(
        timerHandle,
        this,
        &AMonsterRampageSpawnManager::SpawnMonster,
        spawnTime
    );
}

void AMonsterRampageSpawnManager::DecreaseSpawnCount(
    AActor* spawnPoint)
{
    if (!IsValid(spawnPoint))
    {
        return;
    }

    int32* currentCount =
        spawnPointMonsterCount.Find(spawnPoint);

    if (currentCount && *currentCount > 0)
    {
        (*currentCount)--;
    }
}
