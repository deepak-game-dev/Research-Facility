
#include "RF_BTTask_FindPatrolPoint.h"

#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "Engine/TargetPoint.h"
#include "Kismet/GameplayStatics.h"
#include "AIController.h"

URF_BTTask_FindPatrolPoint::URF_BTTask_FindPatrolPoint()
{
    NodeName = TEXT("Find Patrol Point");

    PatrolLocationKey.AddVectorFilter(
        this,
        GET_MEMBER_NAME_CHECKED(
            URF_BTTask_FindPatrolPoint,
            PatrolLocationKey
        )
    );
}

EBTNodeResult::Type URF_BTTask_FindPatrolPoint::ExecuteTask(
    UBehaviorTreeComponent& OwnerComp,
    uint8* NodeMemory
)
{
    UBlackboardComponent* EnemyBlackboard =
        OwnerComp.GetBlackboardComponent();

    if (!EnemyBlackboard)
    {
        return EBTNodeResult::Failed;
    }

    TArray<AActor*> PatrolPoints;

    UGameplayStatics::GetAllActorsOfClass(
        GetWorld(),
        ATargetPoint::StaticClass(),
        PatrolPoints
    );

    if (PatrolPoints.Num() == 0)
    {
        UE_LOG(LogTemp, Error, TEXT("No patrol points found!"));
        return EBTNodeResult::Failed;
    }

    const int32 RandomIndex = FMath::RandRange(
        0,
        PatrolPoints.Num() - 1
    );

    AActor* SelectedPoint = PatrolPoints[RandomIndex];

    if (!SelectedPoint)
    {
        return EBTNodeResult::Failed;
    }

    EnemyBlackboard->SetValueAsVector(
        PatrolLocationKey.SelectedKeyName,
        SelectedPoint->GetActorLocation()
    );

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("Patrol destination selected: %s"),
        *SelectedPoint->GetName()
    );

    return EBTNodeResult::Succeeded;
}


