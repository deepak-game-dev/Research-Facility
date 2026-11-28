#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RF_InteractInterface.h"
#include "RF_SecurityTerminal.generated.h"

class UStaticMeshComponent;

UCLASS()
class RESEARCHFACILITY_API ARF_SecurityTerminal : public AActor, public IRF_InteractInterface
{
	GENERATED_BODY()

public:
	ARF_SecurityTerminal();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
		UStaticMeshComponent* TerminalMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Terminal")
		bool bTerminalActivated;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Terminal")
		FString RequiredObjectiveName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Terminal")
		FString NextObjectiveTitle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Terminal")
		FString NextObjectiveDescription;

public:
	virtual void Interact_Implementation(AActor* Interactor) override;
};




