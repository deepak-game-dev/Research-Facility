#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RF_InteractInterface.h"
#include "RF_PowerSystem.generated.h"

class UStaticMeshComponent;
class ALight;

UCLASS()
class RESEARCHFACILITY_API ARF_PowerSystem : public AActor, public IRF_InteractInterface
{
	GENERATED_BODY()

public:
	ARF_PowerSystem();

protected:
	virtual void BeginPlay() override;

	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
		UStaticMeshComponent* PowerPanelMesh;

	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Power System")
		bool bPowerActivated = false;

	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Power System")
		TArray<ALight*> FacilityLights;

public:
	virtual void Interact_Implementation(AActor* InteractingActor) override;
};

