#include "RF_Keycard.h"
#include "RF_PlayerCharacter.h"
#include "RF_ObjectiveManager.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/Engine.h"

ARF_Keycard::ARF_Keycard()
{
	PrimaryActorTick.bCanEverTick = false;

	KeycardMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("KeycardMesh"));
	RootComponent = KeycardMesh;

	KeycardMesh->SetCollisionProfileName(TEXT("BlockAll"));
	bCollected = false;
}

void ARF_Keycard::Interact_Implementation(AActor* InteractingActor)
{
	// G4.1 — Prevent repeated collection
	if (bCollected)
	{
		return;
	}

	ARF_PlayerCharacter* Player = Cast<ARF_PlayerCharacter>(InteractingActor);
	if (!Player)
	{
		return;
	}

	// Find ObjectiveManager once at the top
	ARF_ObjectiveManager* ObjectiveManager = Cast<ARF_ObjectiveManager>(
		UGameplayStatics::GetActorOfClass(GetWorld(), ARF_ObjectiveManager::StaticClass())
		);

	// Enforce strict mission order: must start mission ("Find Security Keycard") before collecting keycard
	if (ObjectiveManager &&
		(!ObjectiveManager->IsObjectiveActive() ||
			!ObjectiveManager->GetCurrentObjectiveName().TrimStartAndEnd().Equals(TEXT("Find Security Keycard"), ESearchCase::IgnoreCase)))
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, TEXT("START THE MISSION FIRST!"));
		}
		return;
	}

	bCollected = true;
	Player->AddSecurityKeycard();

	UE_LOG(LogTemp, Warning, TEXT("SECURITY KEYCARD COLLECTED"));
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, TEXT("SECURITY KEYCARD COLLECTED"));
	}

	
	if (ObjectiveManager)
	{
		ObjectiveManager->CompleteObjective();

		ObjectiveManager->ActivateObjective(
			TEXT("Access Control Room"),
			TEXT("Use the security keycard to enter the Control Room.")
		);
	}

	Destroy();
}



