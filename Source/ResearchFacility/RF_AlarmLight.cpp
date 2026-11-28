#include "RF_AlarmLight.h"
#include "RF_FacilityManager.h"
#include "Components/PointLightComponent.h"
#include "Kismet/GameplayStatics.h"

ARF_AlarmLight::ARF_AlarmLight()
{
	PrimaryActorTick.bCanEverTick = true;

	WarningLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("WarningLight"));
	RootComponent = WarningLight;

	WarningLight->SetLightColor(FLinearColor::Red);
	WarningLight->SetIntensity(0.0f);
	WarningLight->SetVisibility(false);
}

void ARF_AlarmLight::BeginPlay()
{
	Super::BeginPlay();

	CachedFacilityManager = Cast<ARF_FacilityManager>(
		UGameplayStatics::GetActorOfClass(GetWorld(), ARF_FacilityManager::StaticClass())
		);
}

void ARF_AlarmLight::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!CachedFacilityManager)
	{
		return;
	}

	if (CachedFacilityManager->IsAlarmActive())
	{
		WarningLight->SetVisibility(true);
		// Smooth pulsing red emergency flash
		const float Pulse = (FMath::Sin(GetWorld()->GetTimeSeconds() * FlashSpeed) + 1.0f) * 0.5f;
		WarningLight->SetIntensity(LightIntensity * Pulse);
	}
	else
	{
		WarningLight->SetIntensity(0.0f);
		WarningLight->SetVisibility(false);
	}
}


