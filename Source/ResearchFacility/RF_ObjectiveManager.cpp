#include "RF_ObjectiveManager.h"
#include "RF_MissionManager.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/Engine.h"

ARF_ObjectiveManager::ARF_ObjectiveManager()
{
	PrimaryActorTick.bCanEverTick = false;

	CurrentObjectiveName = TEXT("Awaiting Mission");
	CurrentObjectiveDescription = TEXT("");
	bObjectiveCompleted = false;
	bObjectiveActive = false;
	bObjectiveFailed = false;
}

void ARF_ObjectiveManager::ActivateObjective(const FString& NewObjectiveName, const FString& NewObjectiveDescription)
{
	if (bObjectiveActive && CurrentObjectiveName.Equals(NewObjectiveName))
	{
		return;
	}

	CurrentObjectiveName = NewObjectiveName;
	CurrentObjectiveDescription = NewObjectiveDescription;
	bObjectiveActive = true;
	bObjectiveCompleted = false;
	bObjectiveFailed = false;

	OnObjectiveUpdated.Broadcast(CurrentObjectiveName, CurrentObjectiveDescription);

	UE_LOG(LogTemp, Warning, TEXT("NEW OBJECTIVE: %s - %s"), *CurrentObjectiveName, *CurrentObjectiveDescription);
}

void ARF_ObjectiveManager::CompleteObjective()
{
	if (!bObjectiveActive || bObjectiveCompleted)
	{
		return;
	}

	bObjectiveCompleted = true;
	bObjectiveActive = false;

	OnObjectiveUpdated.Broadcast(
		FString::Printf(TEXT("%s (Completed)"), *CurrentObjectiveName),
		CurrentObjectiveDescription
	);

	UE_LOG(LogTemp, Warning, TEXT("OBJECTIVE COMPLETED: %s"), *CurrentObjectiveName);
}

void ARF_ObjectiveManager::FailObjective()
{
	if (!bObjectiveActive || bObjectiveFailed)
	{
		return;
	}

	bObjectiveFailed = true;
	bObjectiveActive = false;

	OnObjectiveUpdated.Broadcast(
		FString::Printf(TEXT("%s (Failed)"), *CurrentObjectiveName),
		CurrentObjectiveDescription
	);

	ARF_MissionManager* MissionManager = Cast<ARF_MissionManager>(
		UGameplayStatics::GetActorOfClass(GetWorld(), ARF_MissionManager::StaticClass())
		);

	if (MissionManager)
	{
		MissionManager->FailMission();
	}
}


