#include "RF_PowerGenerator.h"
#include "RF_FacilityManager.h"
#include "RF_ObjectiveManager.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/Engine.h"

ARF_PowerGenerator::ARF_PowerGenerator()
{
	PrimaryActorTick.bCanEverTick = false;

	GeneratorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GeneratorMesh"));
	RootComponent = GeneratorMesh;

	GeneratorMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	GeneratorMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
	GeneratorMesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
}

void ARF_PowerGenerator::Interact_Implementation(AActor* Interactor)
{
	if (!Interactor)
	{
		return;
	}

	ARF_FacilityManager* FacilityManager = Cast<ARF_FacilityManager>(
		UGameplayStatics::GetActorOfClass(GetWorld(), ARF_FacilityManager::StaticClass())
		);

	if (!FacilityManager)
	{
		UE_LOG(LogTemp, Error, TEXT("RF_PowerGenerator: No RF_FacilityManager found in level!"));
		return;
	}

	if (FacilityManager->IsPowerOn())
	{
		UE_LOG(LogTemp, Warning, TEXT("GENERATOR ALREADY RUNNING - POWER IS ON"));
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Yellow, TEXT("GENERATOR ALREADY RUNNING - POWER IS ON"));
		}
		return;
	}

	FacilityManager->ActivatePower();

	
	ARF_ObjectiveManager* ObjectiveManager = Cast<ARF_ObjectiveManager>(
		UGameplayStatics::GetActorOfClass(GetWorld(), ARF_ObjectiveManager::StaticClass())
		);

	if (ObjectiveManager)
	{
		if (ObjectiveManager->IsObjectiveActive() &&
			ObjectiveManager->GetCurrentObjectiveName().Equals(TEXT("Restore Facility Power")))
		{
			ObjectiveManager->CompleteObjective();
		}

		ObjectiveManager->ActivateObjective(
			TEXT("Escape the Facility"),
			TEXT("Unlock the secure exit door and take the elevator to escape.")
		);
	}
}


