#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RF_MissionStartTrigger.generated.h"

class UBoxComponent;

UCLASS()
class RESEARCHFACILITY_API ARF_MissionStartTrigger : public AActor
{
	GENERATED_BODY()

public:
	ARF_MissionStartTrigger();

protected:
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
		UBoxComponent* MissionTrigger;

	UFUNCTION()
		void OnTriggerBeginOverlap(
			UPrimitiveComponent* OverlappedComponent,
			AActor* OtherActor,
			UPrimitiveComponent* OtherComp,
			int32 OtherBodyIndex,
			bool bFromSweep,
			const FHitResult& SweepResult
		);
};

