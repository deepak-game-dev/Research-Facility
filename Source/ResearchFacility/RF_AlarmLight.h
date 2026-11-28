#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RF_AlarmLight.generated.h"

class UPointLightComponent;
class ARF_FacilityManager;

UCLASS()
class RESEARCHFACILITY_API ARF_AlarmLight : public AActor
{
	GENERATED_BODY()

public:
	ARF_AlarmLight();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
		UPointLightComponent* WarningLight;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Alarm Light")
		float LightIntensity = 5000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Alarm Light")
		float FlashSpeed = 6.0f;

private:
	ARF_FacilityManager* CachedFacilityManager;

public:
	virtual void Tick(float DeltaTime) override;
};

