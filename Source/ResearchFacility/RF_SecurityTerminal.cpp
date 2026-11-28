#include "RF_SecurityTerminal.h"
#include "RF_ObjectiveManager.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/Engine.h"

ARF_SecurityTerminal::ARF_SecurityTerminal()
{
	PrimaryActorTick.bCanEverTick = false;

	TerminalMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TerminalMesh"));
	RootComponent = TerminalMesh;

	TerminalMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	TerminalMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
	TerminalMesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	bTerminalActivated = false;
	RequiredObjectiveName = TEXT("Access Security Terminal");
	NextObjectiveTitle = TEXT("Restore Facility Power");
	NextObjectiveDescription = TEXT("Activate the power generator to restore facility electricity.");
}

void ARF_SecurityTerminal::Interact_Implementation(AActor* Interactor)
{
	if (!Interactor)
	{
		return;
	}

	if (bTerminalActivated)
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Yellow, TEXT("SECURITY TERMINAL ALREADY ACTIVATED"));
		}
		return;
	}

	ARF_ObjectiveManager* ObjectiveManager = Cast<ARF_ObjectiveManager>(
		UGameplayStatics::GetActorOfClass(GetWorld(), ARF_ObjectiveManager::StaticClass())
		);

	
	if (ObjectiveManager && ObjectiveManager->IsObjectiveActive())
	{
		FString CurrentObj = ObjectiveManager->GetCurrentObjectiveName().TrimStartAndEnd();
		FString RequiredObj = RequiredObjectiveName.TrimStartAndEnd();

		if (!RequiredObj.IsEmpty() && !CurrentObj.Equals(RequiredObj, ESearchCase::IgnoreCase))
		{
			FString DebugMsg = FString::Printf(
				TEXT("TERMINAL LOCKED! Manager has: [%s] | Terminal expects: [%s]"),
				*CurrentObj,
				*RequiredObj
			);
			UE_LOG(LogTemp, Warning, TEXT("%s"), *DebugMsg);
			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(-1, 6.0f, FColor::Red, DebugMsg);
			}
			return;
		}
	}

	
	bTerminalActivated = true;

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, TEXT("SECURITY TERMINAL ACCESSED"));
	}

	
	if (ObjectiveManager)
	{
		ObjectiveManager->CompleteObjective();

		FString NextTitle = NextObjectiveTitle.TrimStartAndEnd();
		if (!NextTitle.IsEmpty())
		{
			ObjectiveManager->ActivateObjective(NextTitle, NextObjectiveDescription);
		}
	}
}




