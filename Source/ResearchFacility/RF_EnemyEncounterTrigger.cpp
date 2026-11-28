#include "RF_EnemyEncounterTrigger.h"
#include "RF_PlayerCharacter.h"
#include "RF_ObjectiveManager.h"
#include "RF_MissionManager.h"
#include "Components/BoxComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/Engine.h"

ARF_EnemyEncounterTrigger::ARF_EnemyEncounterTrigger()
{
	PrimaryActorTick.bCanEverTick = true;

	EncounterTrigger = CreateDefaultSubobject<UBoxComponent>(TEXT("EncounterTrigger"));
	RootComponent = EncounterTrigger;

	EncounterTrigger->SetBoxExtent(FVector(300.0f, 300.0f, 150.0f));
	EncounterTrigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	EncounterTrigger->SetCollisionResponseToAllChannels(ECR_Ignore);
	EncounterTrigger->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

	EncounterTrigger->OnComponentBeginOverlap.AddDynamic(this, &ARF_EnemyEncounterTrigger::OnEncounterBeginOverlap);
}

void ARF_EnemyEncounterTrigger::OnEncounterBeginOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	if (bEncounterActive || bEncounterCompleted)
	{
		return;
	}

	ARF_PlayerCharacter* Player = Cast<ARF_PlayerCharacter>(OtherActor);
	if (!Player)
	{
		return;
	}

	EncounterEnemies.RemoveAll([](ACharacter* Enemy) { return Enemy == nullptr; });
	RemainingEnemies = EncounterEnemies.Num();

	if (RemainingEnemies <= 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("RF_EnemyEncounterTrigger: No enemies assigned in EncounterEnemies array!"));
		return;
	}

	bEncounterActive = true;
	UE_LOG(LogTemp, Warning, TEXT("ENEMY ENCOUNTER STARTED - REMAINING ENEMIES: %d"), RemainingEnemies);
}

void ARF_EnemyEncounterTrigger::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bEncounterActive || bEncounterCompleted)
	{
		return;
	}

	int32 AliveCount = 0;

	for (int32 i = EncounterEnemies.Num() - 1; i >= 0; --i)
	{
		ACharacter* Enemy = EncounterEnemies[i];

		if (!IsValid(Enemy) || Enemy->IsPendingKill())
		{
			EncounterEnemies.RemoveAt(i);
			continue;
		}

		UCapsuleComponent* Capsule = Enemy->GetCapsuleComponent();
		if (Capsule && Capsule->GetCollisionEnabled() == ECollisionEnabled::NoCollision)
		{
			EncounterEnemies.RemoveAt(i);
			continue;
		}

		AliveCount++;
	}

	if (AliveCount != RemainingEnemies)
	{
		RemainingEnemies = AliveCount;
		UE_LOG(LogTemp, Warning, TEXT("ENEMY DEFEATED - REMAINING ENEMIES: %d"), RemainingEnemies);
	}

	if (RemainingEnemies <= 0)
	{
		CompleteEncounter();
	}
}

void ARF_EnemyEncounterTrigger::CompleteEncounter()
{
	bEncounterActive = false;
	bEncounterCompleted = true;

	UE_LOG(LogTemp, Warning, TEXT("ALL HOSTILE ENEMIES IN ENCOUNTER ELIMINATED"));
}



