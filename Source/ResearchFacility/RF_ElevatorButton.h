#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RF_InteractInterface.h"
#include "RF_ElevatorButton.generated.h"

class UStaticMeshComponent;
class ARF_Elevator;

UCLASS()
class RESEARCHFACILITY_API ARF_ElevatorButton : public AActor, public IRF_InteractInterface
{
	GENERATED_BODY()

public:
	ARF_ElevatorButton();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
		UStaticMeshComponent* ButtonMesh;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Elevator Button")
		ARF_Elevator* TargetElevator;

	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Elevator Button")
		bool bRequestUp = true;

public:
	virtual void Interact_Implementation(AActor* InteractingActor) override;
};

