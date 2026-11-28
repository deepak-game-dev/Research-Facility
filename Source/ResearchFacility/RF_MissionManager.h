#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RF_MissionManager.generated.h"

class UUserWidget;

UENUM(BlueprintType)
enum class ERF_MissionState : uint8
{
	NotStarted	UMETA(DisplayName = "Not Started"),
	InProgress	UMETA(DisplayName = "In Progress"),
	Completed	UMETA(DisplayName = "Completed"),
	Failed		UMETA(DisplayName = "Failed")
};

UCLASS()
class RESEARCHFACILITY_API ARF_MissionManager : public AActor
{
	GENERATED_BODY()

public:
	ARF_MissionManager();
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
		TSubclassOf<UUserWidget> MissionCompleteClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
		UUserWidget* MissionCompleteInstance;

protected:
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mission")
		ERF_MissionState CurrentMissionState;

public:

	UFUNCTION(BlueprintCallable, Category = "Mission")
		void StartMission();

	UFUNCTION(BlueprintCallable, Category = "Mission")
		void CompleteMission();

	UFUNCTION(BlueprintCallable, Category = "Mission")
		void FailMission();

	UFUNCTION(BlueprintPure, Category = "Mission")
		ERF_MissionState GetMissionState() const { return CurrentMissionState; }
};

