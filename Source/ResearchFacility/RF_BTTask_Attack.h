
#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "RF_BTTask_Attack.generated.h"

UCLASS()
class RESEARCHFACILITY_API URF_BTTask_Attack : public UBTTaskNode
{
    GENERATED_BODY()

public:
    URF_BTTask_Attack();

    virtual EBTNodeResult::Type ExecuteTask(
        UBehaviorTreeComponent& OwnerComp,
        uint8* NodeMemory
    ) override;

protected:
    UPROPERTY(EditAnywhere, Category = "Combat")
        float AttackDamage = 10.0f;

    UPROPERTY(EditAnywhere, Category = "Combat")
        float AttackRange = 250.0f;
};

