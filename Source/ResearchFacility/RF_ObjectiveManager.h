#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RF_ObjectiveManager.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
FOnObjectiveUpdated,
const FString&, ObjectiveName,
const FString&, ObjectiveDescription
);

UCLASS()
class RESEARCHFACILITY_API ARF_ObjectiveManager : public AActor
{
	GENERATED_BODY()

public:
	ARF_ObjectiveManager();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Objective")
		FString CurrentObjectiveName;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Objective")
		FString CurrentObjectiveDescription;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Objective")
		bool bObjectiveCompleted;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Objective")
		bool bObjectiveActive;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Objective")
		bool bObjectiveFailed;

public:
	UPROPERTY(BlueprintAssignable, Category = "Objective")
		FOnObjectiveUpdated OnObjectiveUpdated;

	UFUNCTION(BlueprintCallable, Category = "Objective")
		void ActivateObjective(const FString& NewObjectiveName, const FString& NewObjectiveDescription);

	UFUNCTION(BlueprintCallable, Category = "Objective")
		void CompleteObjective();

	UFUNCTION(BlueprintCallable, Category = "Objective")
		void FailObjective();

	UFUNCTION(BlueprintPure, Category = "Objective")
		FString GetCurrentObjectiveName() const { return CurrentObjectiveName; }

	UFUNCTION(BlueprintPure, Category = "Objective")
		FString GetCurrentObjectiveDescription() const { return CurrentObjectiveDescription; }

	UFUNCTION(BlueprintPure, Category = "Objective")
		bool IsObjectiveActive() const { return bObjectiveActive; }

	UFUNCTION(BlueprintPure, Category = "Objective")
		bool IsObjectiveCompleted() const { return bObjectiveCompleted; }
};


