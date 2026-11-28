
#include "RF_BTTask_Attack.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "RF_PlayerCharacter.h"
#include "Kismet/GameplayStatics.h"

URF_BTTask_Attack::URF_BTTask_Attack()
{
    NodeName = TEXT("Attack Player");
}

EBTNodeResult::Type URF_BTTask_Attack::ExecuteTask(
    UBehaviorTreeComponent& OwnerComp,
    uint8* NodeMemory
)
{
    AAIController* AIController = OwnerComp.GetAIOwner();

    if (!AIController)
    {
        return EBTNodeResult::Failed;
    }

    APawn* EnemyPawn = AIController->GetPawn();

    UBlackboardComponent* Blackboard =
        OwnerComp.GetBlackboardComponent();

    if (!EnemyPawn || !Blackboard)
    {
        return EBTNodeResult::Failed;
    }

    ARF_PlayerCharacter* Player =
        Cast<ARF_PlayerCharacter>(
            Blackboard->GetValueAsObject(TEXT("TargetActor"))
            );

    if (!Player || Player->IsPlayerDead())
    {
        return EBTNodeResult::Failed;
    }

    const float Distance = FVector::Dist(
        EnemyPawn->GetActorLocation(),
        Player->GetActorLocation()
    );

    if (Distance > AttackRange)
    {
        return EBTNodeResult::Failed;
    }

    // Face the player
    AIController->SetFocus(Player);

    UGameplayStatics::ApplyDamage(
        Player,
        AttackDamage,
        AIController,
        EnemyPawn,
        UDamageType::StaticClass()
    );

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("ENEMY ATTACKED PLAYER - DAMAGE: %f"),
        AttackDamage
    );

    return EBTNodeResult::Succeeded;
}


