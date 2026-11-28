
#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Perception/AIPerceptionTypes.h"
#include "RF_EnemyAIController.generated.h"

class UBehaviorTree;
class UAIPerceptionComponent;
class UAISenseConfig_Sight;

UCLASS()
class RESEARCHFACILITY_API ARF_EnemyAIController : public AAIController
{
    GENERATED_BODY()

public:
    ARF_EnemyAIController();

protected:
    virtual void OnPossess(APawn* InPawn) override;

    UFUNCTION()
        void OnTargetPerceptionUpdated(
            AActor* Actor,
            FAIStimulus Stimulus
        );

private:
    UPROPERTY(VisibleAnywhere, Category = "AI")
        UAIPerceptionComponent* AIPerception;

    UPROPERTY()
        UAISenseConfig_Sight* SightConfig;

    UPROPERTY()
        UBehaviorTree* ActiveBehaviorTree;
};


