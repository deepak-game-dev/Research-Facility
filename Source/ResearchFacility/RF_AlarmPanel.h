#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RF_InteractInterface.h"
#include "RF_AlarmPanel.generated.h"

class UStaticMeshComponent;
class UAudioComponent;

UCLASS()
class RESEARCHFACILITY_API ARF_AlarmPanel : public AActor, public IRF_InteractInterface
{
	GENERATED_BODY()

public:
	ARF_AlarmPanel();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
		UStaticMeshComponent* PanelMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
		UAudioComponent* AlarmAudio;

public:
	virtual void Interact_Implementation(AActor* InteractingActor) override;
};

