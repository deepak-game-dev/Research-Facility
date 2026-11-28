#include "RF_FacilityManager.h"
#include "Engine/Engine.h"

ARF_FacilityManager::ARF_FacilityManager()
{
	PrimaryActorTick.bCanEverTick = false;

	bPowerOn = false;
	bAlarmActive = false;
}

void ARF_FacilityManager::ActivatePower()
{
	if (bPowerOn)
	{
		return;
	}

	bPowerOn = true;

	UE_LOG(LogTemp, Warning, TEXT("FACILITY POWER RESTORED"));
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 4.0f, FColor::Green, TEXT("FACILITY POWER RESTORED"));
	}
}

void ARF_FacilityManager::ActivateAlarm()
{
	if (!bAlarmActive)
	{
		bAlarmActive = true;
		UE_LOG(LogTemp, Warning, TEXT("FACILITY ALARM ACTIVATED"));
	}
}

void ARF_FacilityManager::DeactivateAlarm()
{
	if (bAlarmActive)
	{
		bAlarmActive = false;
		UE_LOG(LogTemp, Warning, TEXT("FACILITY ALARM DEACTIVATED"));
	}
}


