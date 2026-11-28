

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RF_ControlRoomTrigger.generated.h"

UCLASS()
class RESEARCHFACILITY_API ARF_ControlRoomTrigger : public AActor
{
	GENERATED_BODY()
	
public:	
	
	ARF_ControlRoomTrigger();

protected:
	
	virtual void BeginPlay() override;

public:	
	
	virtual void Tick(float DeltaTime) override;

};
