#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RF_InteractInterface.h"
#include "RF_PowerGenerator.generated.h"

class UStaticMeshComponent;

UCLASS()
class RESEARCHFACILITY_API ARF_PowerGenerator : public AActor, public IRF_InteractInterface
{
	GENERATED_BODY()

public:
	ARF_PowerGenerator();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
		UStaticMeshComponent* GeneratorMesh;

public:
	virtual void Interact_Implementation(AActor* Interactor) override;
};
