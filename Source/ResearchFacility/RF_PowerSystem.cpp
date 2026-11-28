#include "RF_PowerSystem.h"
#include "RF_FacilityManager.h"
#include "RF_ObjectiveManager.h"
#include "Components/StaticMeshComponent.h"
#include "Components/LightComponent.h"
#include "Engine/Light.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/Engine.h"

ARF_PowerSystem::ARF_PowerSystem()
{

	PrimaryActorTick.bCanEverTick = false;

	PowerPanelMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PowerPanelMesh"));
	RootComponent = PowerPanelMesh;

	PowerPanelMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	PowerPanelMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
	PowerPanelMesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	bPowerActivated = false;
}

void ARF_PowerSystem::BeginPlay()
{
	Super::BeginPlay();


	for (ALight* LightActor : FacilityLights)
	{
		if (LightActor && LightActor->GetLightComponent())
		{
			LightActor->GetLightComponent()->SetVisibility(false);
		}
	}
}

void ARF_PowerSystem::Interact_Implementation(AActor* InteractingActor)
{
	if (!InteractingActor)
	{
		return;
	}

	if (bPowerActivated)
	{
		UE_LOG(LogTemp, Warning, TEXT("FACILITY POWER IS ALREADY ON"));
		return;
	}

	ARF_ObjectiveManager* ObjectiveManager = Cast<ARF_ObjectiveManager>(
		UGameplayStatics::GetActorOfClass(GetWorld(), ARF_ObjectiveManager::StaticClass())
		);

	
	if (ObjectiveManager &&
		(!ObjectiveManager->IsObjectiveActive() ||
			!ObjectiveManager->GetCurrentObjectiveName().Equals(TEXT("Restore Facility Power"))))
	{
		UE_LOG(LogTemp, Warning, TEXT("POWER LOCKED: ACTIVATE SECURITY TERMINAL FIRST"));
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, TEXT("POWER LOCKED: ACTIVATE SECURITY TERMINAL FIRST"));
		}
		return;
	}

	
	bPowerActivated = true;

	ARF_FacilityManager* FacilityManager = Cast<ARF_FacilityManager>(
		UGameplayStatics::GetActorOfClass(GetWorld(), ARF_FacilityManager::StaticClass())
		);
	if (FacilityManager)
	{
		FacilityManager->ActivatePower();
	}


	for (ALight* LightActor : FacilityLights)
	{
		if (LightActor && LightActor->GetLightComponent())
		{
			LightActor->GetLightComponent()->SetVisibility(true);
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("FACILITY POWER RESTORED"));
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 4.0f, FColor::Green, TEXT("FACILITY POWER RESTORED"));
	}

	
	if (ObjectiveManager)
	{
		ObjectiveManager->CompleteObjective();

		ObjectiveManager->ActivateObjective(
			TEXT("Escape the Facility"),
			TEXT("Unlock the exit door and reach the Exit Area.")
		);
	}
}


