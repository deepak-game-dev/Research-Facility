
#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "RF_BTTask_ClearInvestigation.generated.h"

UCLASS()
class RESEARCHFACILITY_API URF_BTTask_ClearInvestigation : public UBTTaskNode
{
    GENERATED_BODY()

public:
    URF_BTTask_ClearInvestigation();

    virtual EBTNodeResult::Type ExecuteTask(
        UBehaviorTreeComponent& OwnerComp,
        uint8* NodeMemory
    ) override;
};

