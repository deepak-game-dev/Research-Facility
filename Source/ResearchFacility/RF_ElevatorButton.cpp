#include "RF_ElevatorButton.h"
#include "RF_Elevator.h"
#include "Components/StaticMeshComponent.h"

ARF_ElevatorButton::ARF_ElevatorButton()
{
	PrimaryActorTick.bCanEverTick = false;

	ButtonMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ButtonMesh"));
	RootComponent = ButtonMesh;

	ButtonMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	ButtonMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
	ButtonMesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
}

void ARF_ElevatorButton::Interact_Implementation(AActor* InteractingActor)
{
	if (!TargetElevator)
	{
		UE_LOG(LogTemp, Error, TEXT("RF_ElevatorButton: TargetElevator is not assigned!"));
		return;
	}

	if (bRequestUp)
	{
		TargetElevator->MoveToTop();
	}
	else
	{
		TargetElevator->MoveToBottom();
	}
}


