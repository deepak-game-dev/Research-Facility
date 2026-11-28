
#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "RF_BTTask_FindPatrolPoint.generated.h"

UCLASS()
class RESEARCHFACILITY_API URF_BTTask_FindPatrolPoint : public UBTTaskNode
{
    GENERATED_BODY()

public:
    URF_BTTask_FindPatrolPoint();

    virtual EBTNodeResult::Type ExecuteTask(
        UBehaviorTreeComponent& OwnerComp,
        uint8* NodeMemory
    ) override;

protected:
    UPROPERTY(EditAnywhere, Category = "Blackboard")
        FBlackboardKeySelector PatrolLocationKey;
};

