
#include "RF_HealthPickup.h"

#include "RF_PlayerCharacter.h"
#include "RF_HealthComponent.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"


ARF_HealthPickup::ARF_HealthPickup()
{
    PrimaryActorTick.bCanEverTick = false;

   
    PickupCollision =
        CreateDefaultSubobject<USphereComponent>(
            TEXT("PickupCollision")
            );

    SetRootComponent(PickupCollision);

    PickupCollision->InitSphereRadius(90.0f);

    PickupCollision->SetCollisionEnabled(
        ECollisionEnabled::QueryOnly
    );

    PickupCollision->SetCollisionResponseToAllChannels(
        ECR_Ignore
    );

    PickupCollision->SetCollisionResponseToChannel(
        ECC_Pawn,
        ECR_Overlap
    );

    PickupCollision->SetGenerateOverlapEvents(true);

    // Visual mesh
    PickupMesh =
        CreateDefaultSubobject<UStaticMeshComponent>(
            TEXT("PickupMesh")
            );

    PickupMesh->SetupAttachment(PickupCollision);

    PickupMesh->SetCollisionEnabled(
        ECollisionEnabled::NoCollision
    );

   
    PickupCollision->OnComponentBeginOverlap.AddDynamic(
        this,
        &ARF_HealthPickup::HandleOverlap
    );
}

void ARF_HealthPickup::HandleOverlap(
    UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex,
    bool bFromSweep,
    const FHitResult& SweepResult
)
{
    ARF_PlayerCharacter* Player =
        Cast<ARF_PlayerCharacter>(OtherActor);

    if (Player == nullptr ||
        Player->HealthComponent == nullptr)
    {
        return;
    }

    const float PreviousHealth =
        Player->HealthComponent->CurrentHealth;

    if (PreviousHealth >=
        Player->HealthComponent->MaxHealth)
    {
        return;
    }

    Player->ApplyHealing(HealAmount);

    const float NewHealth =
        Player->HealthComponent->CurrentHealth;

    if (NewHealth > PreviousHealth)
    {
        Destroy();
    }
}


