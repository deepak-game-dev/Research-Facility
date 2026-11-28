#include "RF_MissionStartTrigger.h"
#include "RF_PlayerCharacter.h"
#include "RF_MissionManager.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/Engine.h"

ARF_MissionStartTrigger::ARF_MissionStartTrigger()
{
	// G3.1 — Disable unnecessary ticking
	PrimaryActorTick.bCanEverTick = false;

	MissionTrigger = CreateDefaultSubobject<UBoxComponent>(TEXT("MissionTrigger"));
	RootComponent = MissionTrigger;

	MissionTrigger->SetBoxExtent(FVector(150.0f, 150.0f, 100.0f));
	MissionTrigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	MissionTrigger->SetCollisionResponseToAllChannels(ECR_Ignore);
	MissionTrigger->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

	
	MissionTrigger->OnComponentBeginOverlap.AddDynamic(this, &ARF_MissionStartTrigger::OnTriggerBeginOverlap);
}

void ARF_MissionStartTrigger::OnTriggerBeginOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	ARF_PlayerCharacter* Player = Cast<ARF_PlayerCharacter>(OtherActor);
	if (!Player)
	{
		return;
	}

	ARF_MissionManager* MissionManager = Cast<ARF_MissionManager>(
		UGameplayStatics::GetActorOfClass(GetWorld(), ARF_MissionManager::StaticClass())
		);

	if (MissionManager && MissionManager->GetMissionState() == ERF_MissionState::NotStarted)
	{
		UE_LOG(LogTemp, Warning, TEXT("PLAYER ENTERED FACILITY"));
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Cyan, TEXT("PLAYER ENTERED FACILITY"));
		}

		
		MissionManager->StartMission();
	}
}


