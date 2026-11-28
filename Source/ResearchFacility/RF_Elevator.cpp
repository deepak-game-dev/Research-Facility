#include "RF_Elevator.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Engine/Engine.h"

ARF_Elevator::ARF_Elevator()
{
	PrimaryActorTick.bCanEverTick = true;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	RootComponent = SceneRoot;

	// Platform mesh (BlockAll ensures player stands on it smoothly without falling through)
	ElevatorPlatform = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ElevatorPlatform"));
	ElevatorPlatform->SetupAttachment(SceneRoot);
	ElevatorPlatform->SetCollisionProfileName(TEXT("BlockAll"));

	// Trigger/Interaction box attached to the platform
	ElevatorTrigger = CreateDefaultSubobject<UBoxComponent>(TEXT("ElevatorTrigger"));
	ElevatorTrigger->SetupAttachment(ElevatorPlatform);
	ElevatorTrigger->SetBoxExtent(FVector(100.0f, 100.0f, 100.0f));
	ElevatorTrigger->SetRelativeLocation(FVector(0.0f, 0.0f, 100.0f));
	ElevatorTrigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	ElevatorTrigger->SetCollisionResponseToAllChannels(ECR_Ignore);
	ElevatorTrigger->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
}

void ARF_Elevator::BeginPlay()
{
	Super::BeginPlay();

	// 1. Store starting location as BottomLocation (world space)
	BottomLocation = GetActorLocation();

	// Convert TopLocation widget offset into world space
	TopLocation = BottomLocation + TopLocation;

	if (bIsAtTop)
	{
		SetActorLocation(TopLocation);
		TargetLocation = TopLocation;
	}
	else
	{
		TargetLocation = BottomLocation;
	}

	bIsMoving = false;
}

void ARF_Elevator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bIsMoving)
	{
		return;
	}

	const FVector CurrentLocation = GetActorLocation();
	const FVector NewLocation = FMath::VInterpConstantTo(
		CurrentLocation,
		TargetLocation,
		DeltaTime,
		ElevatorSpeed
	);

	SetActorLocation(NewLocation);

	
	if (FVector::Dist(NewLocation, TargetLocation) <= 1.0f)
	{
		SetActorLocation(TargetLocation);
		bIsMoving = false;
		bIsAtTop = (FVector::Dist(TargetLocation, TopLocation) <= 1.0f);

		UE_LOG(LogTemp, Warning, TEXT("ELEVATOR ARRIVED AT DESTINATION"));
	}
}

void ARF_Elevator::MoveToTop()
{
	if (bIsMoving || bIsAtTop)
	{
		return;
	}

	TargetLocation = TopLocation;
	bIsMoving = true;
	UE_LOG(LogTemp, Warning, TEXT("ELEVATOR MOVING UP"));
}

void ARF_Elevator::MoveToBottom()
{
	if (bIsMoving || !bIsAtTop)
	{
		return;
	}

	TargetLocation = BottomLocation;
	bIsMoving = true;
	UE_LOG(LogTemp, Warning, TEXT("ELEVATOR MOVING DOWN"));
}

void ARF_Elevator::Interact_Implementation(AActor* InteractingActor)
{
	
	if (bIsMoving)
	{
		UE_LOG(LogTemp, Warning, TEXT("ELEVATOR IS CURRENTLY MOVING"));
		return;
	}

	
	if (bIsAtTop)
	{
		MoveToBottom();
	}
	else
	{
		MoveToTop();
	}
}



