#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "RF_EnemyCharacter.generated.h"

class URF_HealthComponent;
class UBehaviorTree;
class UWidgetComponent;

UCLASS()
class RESEARCHFACILITY_API ARF_EnemyCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ARF_EnemyCharacter();

protected:
    virtual void BeginPlay() override;

    UFUNCTION()
        void HandleEnemyHealthChanged(float CurrentHealth, float MaxHealth);

    UFUNCTION()
        void HandleEnemyDeath();

public:
    virtual float TakeDamage(
        float DamageAmount,
        FDamageEvent const& DamageEvent,
        AController* EventInstigator,
        AActor* DamageCauser
    ) override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
        URF_HealthComponent* HealthComponent;

   
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
        UWidgetComponent* EnemyHealthWidget;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "UI")
        FString EnemyDisplayName = TEXT("Security Guard");

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AI")
        UBehaviorTree* BehaviorTreeAsset;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
        float PatrolSpeed = 200.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
        float ChaseSpeed = 450.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
        bool bIsDead = false;
};


