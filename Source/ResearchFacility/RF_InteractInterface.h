

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "RF_InteractInterface.generated.h"

UINTERFACE(MinimalAPI, Blueprintable)
class URF_InteractInterface : public UInterface
{
    GENERATED_BODY()
};

class RESEARCHFACILITY_API IRF_InteractInterface
{
    GENERATED_BODY()

public:

    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
        void Interact(AActor* InteractingActor);
};


