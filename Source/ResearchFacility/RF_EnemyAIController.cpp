
#include "RF_EnemyAIController.h"
#include "RF_EnemyCharacter.h"
#include "RF_PlayerCharacter.h"

#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"

#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"


ARF_EnemyAIController::ARF_EnemyAIController()
{
    
    AIPerception =
        CreateDefaultSubobject<UAIPerceptionComponent>(
            TEXT("AIPerception")
            );


    SightConfig =
        CreateDefaultSubobject<UAISenseConfig_Sight>(
            TEXT("SightConfig")
            );

   
   
    SightConfig->SightRadius = 4000.0f;
    SightConfig->LoseSightRadius = 5000.0f;
    SightConfig->PeripheralVisionAngleDegrees = 180.0f; 


    SightConfig->SetMaxAge(15.0f);

    SightConfig->DetectionByAffiliation.bDetectEnemies = true;
    SightConfig->DetectionByAffiliation.bDetectFriendlies = true;
    SightConfig->DetectionByAffiliation.bDetectNeutrals = true;

   
    AIPerception->ConfigureSense(*SightConfig);

    AIPerception->SetDominantSense(
        SightConfig->GetSenseImplementation()
    );

  
    AIPerception->OnTargetPerceptionUpdated.AddDynamic(
        this,
        &ARF_EnemyAIController::OnTargetPerceptionUpdated
    );
}


void ARF_EnemyAIController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);

    ARF_EnemyCharacter* Enemy =
        Cast<ARF_EnemyCharacter>(InPawn);

    if (!Enemy || Enemy->bIsDead)
    {
        return;
    }

    if (Enemy->BehaviorTreeAsset)
    {
        ActiveBehaviorTree = Enemy->BehaviorTreeAsset;

        RunBehaviorTree(ActiveBehaviorTree);
    }
}


void ARF_EnemyAIController::OnTargetPerceptionUpdated(
    AActor* Actor,
    FAIStimulus Stimulus
)
{
    if (!Actor)
    {
        return;
    }

    ARF_EnemyCharacter* Enemy =
        Cast<ARF_EnemyCharacter>(GetPawn());

    if (!Enemy || Enemy->bIsDead)
    {
        return;
    }

 
    UBlackboardComponent* EnemyBlackboard =
        GetBlackboardComponent();

    if (!EnemyBlackboard)
    {
        return;
    }

    ARF_PlayerCharacter* Player =
        Cast<ARF_PlayerCharacter>(Actor);

    if (!Player || Player->IsPlayerDead())
    {
        return;
    }

   
    if (Stimulus.WasSuccessfullySensed())
    {
        EnemyBlackboard->SetValueAsObject(
            TEXT("TargetActor"),
            Player
        );

        EnemyBlackboard->SetValueAsBool(
            TEXT("CanSeePlayer"),
            true
        );

        EnemyBlackboard->SetValueAsVector(
            TEXT("LastKnownLocation"),
            Player->GetActorLocation()
        );

        EnemyBlackboard->SetValueAsBool(
            TEXT("HasLastKnownLocation"),
            true
        );

        UE_LOG(
            LogTemp,
            Warning,
            TEXT("ENEMY DETECTED PLAYER: %s"),
            *Player->GetName()
        );
    }
    else
    {
     
        EnemyBlackboard->SetValueAsBool(
            TEXT("CanSeePlayer"),
            false
        );

        EnemyBlackboard->ClearValue(
            TEXT("TargetActor")
        );

        UE_LOG(
            LogTemp,
            Warning,
            TEXT("PLAYER LOST - INVESTIGATING LAST LOCATION")
        );
    }
}

