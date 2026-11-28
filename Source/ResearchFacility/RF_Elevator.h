#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RF_InteractInterface.h"
#include "RF_Elevator.generated.h"

class USceneComponent;
class UStaticMeshComponent;
class UBoxComponent;

UCLASS()
class RESEARCHFACILITY_API ARF_Elevator : public AActor, public IRF_InteractInterface
{
	GENERATED_BODY()

public:
	ARF_Elevator();

protected:
	virtual void BeginPlay() override;

	// F9.1 — Components
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
		USceneComponent* SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
		UStaticMeshComponent* ElevatorPlatform;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
		UBoxComponent* ElevatorTrigger;

	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Elevator")
		bool bIsAtTop = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Elevator")
		bool bIsMoving = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Elevator")
		float ElevatorSpeed = 250.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Elevator", meta = (MakeEditWidget = true))
		FVector TopLocation = FVector(0.0f, 0.0f, 400.0f);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Elevator")
		FVector BottomLocation;

private:
	FVector TargetLocation;

public:
	virtual void Tick(float DeltaTime) override;

	// F9.3 — Movement Control
	UFUNCTION(BlueprintCallable, Category = "Elevator")
		void MoveToTop();

	UFUNCTION(BlueprintCallable, Category = "Elevator")
		void MoveToBottom();

	virtual void Interact_Implementation(AActor* InteractingActor) override;
};


