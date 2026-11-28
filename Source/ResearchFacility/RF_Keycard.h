#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RF_InteractInterface.h"
#include "RF_Keycard.generated.h"

class UStaticMeshComponent;

UCLASS()
class RESEARCHFACILITY_API ARF_Keycard
	: public AActor, public IRF_InteractInterface
{
	GENERATED_BODY()

public:
	ARF_Keycard();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Keycard")
		UStaticMeshComponent* KeycardMesh;

	
	bool bCollected = false;

public:
	virtual void Interact_Implementation(
		AActor* InteractingActor
	) override;
};



