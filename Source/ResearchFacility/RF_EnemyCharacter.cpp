#include "RF_EnemyCharacter.h"
#include "RF_HealthComponent.h"
#include "RF_EnemyHealthWidget.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/WidgetComponent.h"

#include "AIController.h"
#include "BrainComponent.h"
#include "BehaviorTree/BehaviorTree.h"

ARF_EnemyCharacter::ARF_EnemyCharacter()
{
    PrimaryActorTick.bCanEverTick = false;

   
    HealthComponent = CreateDefaultSubobject<URF_HealthComponent>(
        TEXT("HealthComponent")
        );

 
    GetCharacterMovement()->MaxWalkSpeed = PatrolSpeed;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    bUseControllerRotationYaw = false;


    EnemyHealthWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("EnemyHealthWidget"));
    EnemyHealthWidget->SetupAttachment(RootComponent);
    EnemyHealthWidget->SetWidgetSpace(EWidgetSpace::Screen);
    EnemyHealthWidget->SetRelativeLocation(FVector(0.0f, 0.0f, 110.0f));
    EnemyHealthWidget->SetDrawSize(FVector2D(140.0f, 40.0f));
}

// Begin Play
void ARF_EnemyCharacter::BeginPlay()
{
    Super::BeginPlay();

    if (HealthComponent)
    {
        HealthComponent->OnDeath.AddDynamic(
            this,
            &ARF_EnemyCharacter::HandleEnemyDeath
        );

        HealthComponent->OnHealthChanged.AddDynamic(
            this,
            &ARF_EnemyCharacter::HandleEnemyHealthChanged
        );
    }

    GetCharacterMovement()->MaxWalkSpeed = PatrolSpeed;
    bIsDead = false;

   
    if (EnemyHealthWidget)
    {
        URF_EnemyHealthWidget* HealthUI = Cast<URF_EnemyHealthWidget>(EnemyHealthWidget->GetUserWidgetObject());
        if (HealthUI)
        {
            HealthUI->SetEnemyName(EnemyDisplayName);
            if (HealthComponent)
            {
                HealthUI->UpdateEnemyHealth(HealthComponent->GetCurrentHealth(), HealthComponent->GetMaxHealth());
            }
        }
    }
}


float ARF_EnemyCharacter::TakeDamage(
    float DamageAmount,
    FDamageEvent const& DamageEvent,
    AController* EventInstigator,
    AActor* DamageCauser
)
{
    if (bIsDead || !HealthComponent || DamageAmount <= 0.0f)
    {
        return 0.0f;
    }

    const float ActualDamage = Super::TakeDamage(
        DamageAmount,
        DamageEvent,
        EventInstigator,
        DamageCauser
    );

    if (ActualDamage <= 0.0f)
    {
        return 0.0f;
    }

    HealthComponent->ApplyDamage(ActualDamage);

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("ENEMY HIT! Damage: %f | Health: %f"),
        ActualDamage,
        HealthComponent->CurrentHealth
    );

    return ActualDamage;
}

void ARF_EnemyCharacter::HandleEnemyHealthChanged(float CurrentHealth, float MaxHealth)
{
    if (EnemyHealthWidget)
    {
        URF_EnemyHealthWidget* HealthUI = Cast<URF_EnemyHealthWidget>(EnemyHealthWidget->GetUserWidgetObject());
        if (HealthUI)
        {
            HealthUI->UpdateEnemyHealth(CurrentHealth, MaxHealth);
        }
    }
}


void ARF_EnemyCharacter::HandleEnemyDeath()
{
    if (bIsDead)
    {
        return;
    }

    bIsDead = true;

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("ENEMY DIED")
    );

  
    if (EnemyHealthWidget)
    {
        EnemyHealthWidget->SetVisibility(false);
    }

   
    GetCharacterMovement()->StopMovementImmediately();
    GetCharacterMovement()->DisableMovement();

   
    AAIController* AIController = Cast<AAIController>(GetController());
    if (AIController)
    {
        AIController->StopMovement();

        if (AIController->GetBrainComponent())
        {
            AIController->GetBrainComponent()->StopLogic(
                TEXT("Enemy Died")
            );
        }
    }

   
    GetCapsuleComponent()->SetCollisionEnabled(
        ECollisionEnabled::NoCollision
    );

    USkeletalMeshComponent* EnemyMesh = GetMesh();
    if (EnemyMesh)
    {
        EnemyMesh->SetCollisionProfileName(TEXT("Ragdoll"));
        EnemyMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
        EnemyMesh->SetSimulatePhysics(true);
        EnemyMesh->SetAllBodiesSimulatePhysics(true);
        EnemyMesh->WakeAllRigidBodies();
    }

   
    SetLifeSpan(10.0f);
}




