#include "RF_MissionManager.h"
#include "RF_ObjectiveManager.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/Engine.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/PlayerController.h"
ARF_MissionManager::ARF_MissionManager()
{
	
	PrimaryActorTick.bCanEverTick = false;

	CurrentMissionState = ERF_MissionState::NotStarted;
}

void ARF_MissionManager::StartMission()
{
	if (CurrentMissionState != ERF_MissionState::NotStarted)
	{
		return;
	}

	CurrentMissionState = ERF_MissionState::InProgress;

	UE_LOG(LogTemp, Warning, TEXT("MISSION STARTED"));
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 4.0f, FColor::Cyan, TEXT("MISSION STARTED"));
	}

	
	ARF_ObjectiveManager* ObjectiveManager = Cast<ARF_ObjectiveManager>(
		UGameplayStatics::GetActorOfClass(GetWorld(), ARF_ObjectiveManager::StaticClass())
		);

	if (ObjectiveManager)
	{
		ObjectiveManager->ActivateObjective(
			TEXT("Find Security Keycard"),
			TEXT("Find the security keycard to access the Control Room.")
		);
	}
}

void ARF_MissionManager::CompleteMission()
{
	
	if (CurrentMissionState != ERF_MissionState::InProgress)
	{
		return;
	}

	CurrentMissionState = ERF_MissionState::Completed;

	if (MissionCompleteClass && !MissionCompleteInstance)
	{
		APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
		if (PC)
		{
			MissionCompleteInstance = CreateWidget<UUserWidget>(PC, MissionCompleteClass);
			if (MissionCompleteInstance)
			{
				MissionCompleteInstance->AddToViewport(10);

				FInputModeUIOnly InputMode;
				InputMode.SetWidgetToFocus(MissionCompleteInstance->TakeWidget());
				PC->SetInputMode(InputMode);
				PC->bShowMouseCursor = true;
			}
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("MISSION COMPLETED"));
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, TEXT("MISSION COMPLETED"));
	}
}

void ARF_MissionManager::FailMission()
{
	
	if (CurrentMissionState != ERF_MissionState::InProgress)
	{
		return;
	}

	CurrentMissionState = ERF_MissionState::Failed;

	UE_LOG(LogTemp, Warning, TEXT("MISSION FAILED"));
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("MISSION FAILED"));
	}
}


