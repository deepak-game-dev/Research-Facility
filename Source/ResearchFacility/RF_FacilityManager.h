#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RF_FacilityManager.generated.h"

UCLASS()
class RESEARCHFACILITY_API ARF_FacilityManager : public AActor
{
	GENERATED_BODY()

public:
	ARF_FacilityManager();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Facility State")
		bool bPowerOn;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Facility State")
		bool bAlarmActive;

public:
	UFUNCTION(BlueprintCallable, Category = "Facility Power")
		void ActivatePower();

	UFUNCTION(BlueprintPure, Category = "Facility Power")
		bool IsPowerOn() const { return bPowerOn; }

	UFUNCTION(BlueprintCallable, Category = "Facility Alarm")
		void ActivateAlarm();

	UFUNCTION(BlueprintCallable, Category = "Facility Alarm")
		void DeactivateAlarm();

	UFUNCTION(BlueprintPure, Category = "Facility Alarm")
		bool IsAlarmActive() const { return bAlarmActive; }
};
