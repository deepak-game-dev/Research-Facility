#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RF_InteractInterface.h"
#include "RF_InteractiveDoor.generated.h"

class USceneComponent;
class UStaticMeshComponent;

UCLASS()
class RESEARCHFACILITY_API ARF_InteractiveDoor : public AActor, public IRF_InteractInterface
{
	GENERATED_BODY()

public:
	ARF_InteractiveDoor();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door|Access")
		bool bRequiresKeycard = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door|Access")
		bool bRequiresPower = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door|Access")
		bool bIsExitDoor = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
		FString RequiredObjectiveName;

	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
		FString NextObjectiveTitle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
		FString NextObjectiveDescription;

public:
	virtual void Tick(float DeltaTime) override;

	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
		USceneComponent* SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
		UStaticMeshComponent* DoorFrame;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
		USceneComponent* DoorPivot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
		UStaticMeshComponent* DoorPanel;

	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
		float OpenAngle = 90.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
		float DoorSpeed = 3.0f;


	UFUNCTION(BlueprintCallable, Category = "Door")
		void ToggleDoor();

	UFUNCTION(BlueprintPure, Category = "Door")
		bool IsDoorOpen() const;

	
	virtual void Interact_Implementation(AActor* InteractingActor) override;

private:
	FRotator ClosedRotation;
	FRotator TargetRotation;
	bool bIsOpen = false;
};





