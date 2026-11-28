#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RF_EnemyEncounterTrigger.generated.h"

class UBoxComponent;
class ACharacter;

UCLASS()
class RESEARCHFACILITY_API ARF_EnemyEncounterTrigger : public AActor
{
	GENERATED_BODY()

public:
	ARF_EnemyEncounterTrigger();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
		UBoxComponent* EncounterTrigger;


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Encounter")
		TArray<ACharacter*> EncounterEnemies;


	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Encounter")
		int32 RemainingEnemies = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Encounter")
		bool bEncounterActive = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Encounter")
		bool bEncounterCompleted = false;

	UFUNCTION()
		void OnEncounterBeginOverlap(
			UPrimitiveComponent* OverlappedComponent,
			AActor* OtherActor,
			UPrimitiveComponent* OtherComp,
			int32 OtherBodyIndex,
			bool bFromSweep,
			const FHitResult& SweepResult
		);

	void CompleteEncounter();

public:
	virtual void Tick(float DeltaTime) override;
};

