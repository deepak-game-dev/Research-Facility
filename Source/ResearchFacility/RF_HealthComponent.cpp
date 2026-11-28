
#include "RF_HealthComponent.h"

URF_HealthComponent::URF_HealthComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void URF_HealthComponent::BeginPlay()
{
    Super::BeginPlay();

   
    MaxHealth = FMath::Max(1.0f, MaxHealth);

   
    CurrentHealth = MaxHealth;

    bDeathEventTriggered = false;

    OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
}

void URF_HealthComponent::ApplyDamage(float DamageAmount)
{
    
    if (DamageAmount <= 0.0f || IsDead())
    {
        return;
    }

   
    const float PreviousHealth = CurrentHealth;

    CurrentHealth = FMath::Clamp(
        CurrentHealth - DamageAmount,
        0.0f,
        MaxHealth
    );

    
    if (!FMath::IsNearlyEqual(PreviousHealth, CurrentHealth))
    {
        OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
    }

    
    if (IsDead() && !bDeathEventTriggered)
    {
        bDeathEventTriggered = true;

        OnDeath.Broadcast();
    }
}

void URF_HealthComponent::Heal(float HealAmount)
{
    if (HealAmount <= 0.0f || IsDead())
    {
        return;
    }

    const float PreviousHealth = CurrentHealth;

    CurrentHealth = FMath::Clamp(
        CurrentHealth + HealAmount,
        0.0f,
        MaxHealth
    );

    if (!FMath::IsNearlyEqual(PreviousHealth, CurrentHealth))
    {
        OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
    }
}

bool URF_HealthComponent::IsDead() const
{
    return CurrentHealth <= 0.0f;
}

float URF_HealthComponent::GetHealthPercentage() const
{
    if (MaxHealth <= 0.0f)
    {
        return 0.0f;
    }

    return CurrentHealth / MaxHealth;
}



