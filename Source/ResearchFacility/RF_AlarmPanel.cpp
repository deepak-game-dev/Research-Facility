#include "RF_AlarmPanel.h"
#include "RF_FacilityManager.h"
#include "Components/StaticMeshComponent.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/Engine.h"

ARF_AlarmPanel::ARF_AlarmPanel()
{
	PrimaryActorTick.bCanEverTick = false;

	PanelMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PanelMesh"));
	RootComponent = PanelMesh;

	PanelMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	PanelMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
	PanelMesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	
	AlarmAudio = CreateDefaultSubobject<UAudioComponent>(TEXT("AlarmAudio"));
	AlarmAudio->SetupAttachment(RootComponent);
	AlarmAudio->bAutoActivate = false;
}

void ARF_AlarmPanel::Interact_Implementation(AActor* InteractingActor)
{
	if (!InteractingActor)
	{
		return;
	}

	ARF_FacilityManager* FacilityManager = Cast<ARF_FacilityManager>(
		UGameplayStatics::GetActorOfClass(GetWorld(), ARF_FacilityManager::StaticClass())
		);

	if (!FacilityManager)
	{
		UE_LOG(LogTemp, Error, TEXT("RF_AlarmPanel: No RF_FacilityManager found in level!"));
		return;
	}

	
	if (!FacilityManager->IsAlarmActive())
	{
		FacilityManager->ActivateAlarm();

		if (AlarmAudio && AlarmAudio->Sound)
		{
			AlarmAudio->Play();
		}

		UE_LOG(LogTemp, Warning, TEXT("SECURITY ALERT - ALARM ACTIVATED"));
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 4.0f, FColor::Red, TEXT("SECURITY ALERT - ALARM ACTIVATED"));
		}
	}
	else
	{
		FacilityManager->DeactivateAlarm();

		if (AlarmAudio && AlarmAudio->IsPlaying())
		{
			AlarmAudio->Stop();
		}

		UE_LOG(LogTemp, Warning, TEXT("SECURITY ALERT CLEARED - ALARM DEACTIVATED"));
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 4.0f, FColor::Green, TEXT("SECURITY ALERT CLEARED - ALARM DEACTIVATED"));
		}
	}
}


