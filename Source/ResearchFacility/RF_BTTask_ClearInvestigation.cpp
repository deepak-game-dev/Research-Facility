
#include "RF_BTTask_ClearInvestigation.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTreeComponent.h"

URF_BTTask_ClearInvestigation::URF_BTTask_ClearInvestigation()
{
    NodeName = TEXT("Clear Investigation");
}

EBTNodeResult::Type URF_BTTask_ClearInvestigation::ExecuteTask(
    UBehaviorTreeComponent& OwnerComp,
    uint8* NodeMemory
)
{
    UBlackboardComponent* Blackboard =
        OwnerComp.GetBlackboardComponent();

    if (!Blackboard)
    {
        return EBTNodeResult::Failed;
    }

    Blackboard->SetValueAsBool(
        TEXT("HasLastKnownLocation"),
        false
    );

    Blackboard->SetValueAsVector(
        TEXT("LastKnownLocation"),
        FVector::ZeroVector
    );

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("INVESTIGATION COMPLETE - RETURNING TO PATROL")
    );

    return EBTNodeResult::Succeeded;
}


