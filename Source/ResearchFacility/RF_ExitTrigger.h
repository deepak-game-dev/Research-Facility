#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RF_ExitTrigger.generated.h"

class UBoxComponent;

UCLASS()
class RESEARCHFACILITY_API ARF_ExitTrigger : public AActor
{
	GENERATED_BODY()

public:
	ARF_ExitTrigger();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
		UBoxComponent* ExitTrigger;

	bool bMissionCompletedTriggered = false;

	UFUNCTION()
		void OnExitBeginOverlap(
			UPrimitiveComponent* OverlappedComponent,
			AActor* OtherActor,
			UPrimitiveComponent* OtherComp,
			int32 OtherBodyIndex,
			bool bFromSweep,
			const FHitResult& SweepResult
		);
};

