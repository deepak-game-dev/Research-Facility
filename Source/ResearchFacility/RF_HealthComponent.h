
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RF_HealthComponent.generated.h"

// Broadcast when health changes
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
FOnHealthChanged,
float, CurrentHealth,
float, MaxHealth
);


DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDeath);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class RESEARCHFACILITY_API URF_HealthComponent : public UActorComponent
{
    GENERATED_BODY()

public:

    URF_HealthComponent();

    UFUNCTION(BlueprintPure, Category = "Health")
        float GetCurrentHealth() const { return CurrentHealth; }


    UFUNCTION(BlueprintPure, Category = "Health")
        float GetMaxHealth() const { return MaxHealth; }

protected:

    virtual void BeginPlay() override;

private:

    bool bDeathEventTriggered = false;

public:

   
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Health")
        float MaxHealth = 100.0f;

  
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Health")
        float CurrentHealth = 100.0f;

   
    UPROPERTY(BlueprintAssignable, Category = "Health")
        FOnHealthChanged OnHealthChanged;

    UPROPERTY(BlueprintAssignable, Category = "Health")
        FOnDeath OnDeath;

   
    UFUNCTION(BlueprintCallable, Category = "Health")
        void ApplyDamage(float DamageAmount);

   
    UFUNCTION(BlueprintCallable, Category = "Health")
        void Heal(float HealAmount);

  
    UFUNCTION(BlueprintPure, Category = "Health")
        bool IsDead() const;

    
    UFUNCTION(BlueprintPure, Category = "Health")
        float GetHealthPercentage() const;
};


