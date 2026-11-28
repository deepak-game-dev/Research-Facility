
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RF_HealthPickup.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UPrimitiveComponent;

UCLASS()
class RESEARCHFACILITY_API ARF_HealthPickup : public AActor
{
    GENERATED_BODY()

public:

    ARF_HealthPickup();

protected:

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pickup")
        USphereComponent* PickupCollision;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pickup")
        UStaticMeshComponent* PickupMesh;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pickup")
        float HealAmount = 25.0f;

    UFUNCTION()
        void HandleOverlap(
            UPrimitiveComponent* OverlappedComponent,
            AActor* OtherActor,
            UPrimitiveComponent* OtherComp,
            int32 OtherBodyIndex,
            bool bFromSweep,
            const FHitResult& SweepResult
        );
};

