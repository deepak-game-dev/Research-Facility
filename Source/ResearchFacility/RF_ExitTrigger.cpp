#include "RF_ExitTrigger.h"
#include "RF_PlayerCharacter.h"
#include "RF_MissionManager.h"
#include "RF_ObjectiveManager.h"
#include "RF_FacilityManager.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/Engine.h"

ARF_ExitTrigger::ARF_ExitTrigger()
{
	PrimaryActorTick.bCanEverTick = false;

	ExitTrigger = CreateDefaultSubobject<UBoxComponent>(TEXT("ExitTrigger"));
	RootComponent = ExitTrigger;

	ExitTrigger->SetBoxExtent(FVector(200.0f, 200.0f, 150.0f));
	ExitTrigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	ExitTrigger->SetCollisionResponseToAllChannels(ECR_Ignore);
	ExitTrigger->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

	ExitTrigger->OnComponentBeginOverlap.AddDynamic(this, &ARF_ExitTrigger::OnExitBeginOverlap);
}

void ARF_ExitTrigger::OnExitBeginOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	if (bMissionCompletedTriggered)
	{
		return;
	}

	ARF_PlayerCharacter* Player = Cast<ARF_PlayerCharacter>(OtherActor);
	if (!Player)
	{
		return;
	}

	ARF_MissionManager* MissionManager = Cast<ARF_MissionManager>(
		UGameplayStatics::GetActorOfClass(GetWorld(), ARF_MissionManager::StaticClass())
		);
	ARF_ObjectiveManager* ObjectiveManager = Cast<ARF_ObjectiveManager>(
		UGameplayStatics::GetActorOfClass(GetWorld(), ARF_ObjectiveManager::StaticClass())
		);
	ARF_FacilityManager* FacilityManager = Cast<ARF_FacilityManager>(
		UGameplayStatics::GetActorOfClass(GetWorld(), ARF_FacilityManager::StaticClass())
		);

	if (!MissionManager || MissionManager->GetMissionState() != ERF_MissionState::InProgress)
	{
		return;
	}

	const bool bHasKeycard = Player->HasSecurityKeycard();
	const bool bPowerOn = (FacilityManager && FacilityManager->IsPowerOn());

	const FString CurrentObj = ObjectiveManager ? ObjectiveManager->GetCurrentObjectiveName().TrimStartAndEnd() : TEXT("");
	const bool bAtFinalObjective = (
		CurrentObj.Equals(TEXT("Use the Exit Lift"), ESearchCase::IgnoreCase) ||
		CurrentObj.Equals(TEXT("Escape the Facility"), ESearchCase::IgnoreCase)
		);

	if (!bHasKeycard || !bPowerOn || !bAtFinalObjective)
	{
		UE_LOG(LogTemp, Warning, TEXT("EXIT DENIED: Keycard=%d, Power=%d, Obj=[%s]"), bHasKeycard, bPowerOn, *CurrentObj);
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red,
				FString::Printf(TEXT("EXIT DENIED! Keycard:%d Power:%d Obj:[%s]"), bHasKeycard, bPowerOn, *CurrentObj));
		}
		return;
	}

	bMissionCompletedTriggered = true;

	if (ObjectiveManager)
	{
		ObjectiveManager->CompleteObjective();
	}

	MissionManager->CompleteMission();

	UE_LOG(LogTemp, Warning, TEXT("RESEARCH FACILITY ESCAPE SUCCESSFUL"));
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 6.0f, FColor::Green, TEXT("RESEARCH FACILITY ESCAPE SUCCESSFUL"));
	}
}



