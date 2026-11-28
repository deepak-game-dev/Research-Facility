#include "RF_InteractiveDoor.h"
#include "RF_PlayerCharacter.h"
#include "RF_FacilityManager.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/Engine.h"
#include "RF_ObjectiveManager.h"

ARF_InteractiveDoor::ARF_InteractiveDoor()
{
	PrimaryActorTick.bCanEverTick = true;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	RootComponent = SceneRoot;

	DoorFrame = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorFrame"));
	DoorFrame->SetupAttachment(SceneRoot);
	DoorFrame->SetCollisionProfileName(TEXT("BlockAll"));
	DoorFrame->SetCanEverAffectNavigation(false);

	DoorPivot = CreateDefaultSubobject<USceneComponent>(TEXT("DoorPivot"));
	DoorPivot->SetupAttachment(SceneRoot);

	DoorPanel = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorPanel"));
	DoorPanel->SetupAttachment(DoorPivot);
	DoorPanel->SetCollisionProfileName(TEXT("BlockAll"));
	DoorPanel->SetCanEverAffectNavigation(false);
}

void ARF_InteractiveDoor::BeginPlay()
{
	Super::BeginPlay();

	ClosedRotation = DoorPivot->GetRelativeRotation();
	TargetRotation = ClosedRotation;
	bIsOpen = false;
}

void ARF_InteractiveDoor::ToggleDoor()
{
	bIsOpen = !bIsOpen;

	if (bIsOpen)
	{
		TargetRotation = ClosedRotation + FRotator(0.0f, OpenAngle, 0.0f);
		UE_LOG(LogTemp, Warning, TEXT("DOOR OPENING"));
	}
	else
	{
		TargetRotation = ClosedRotation;
		UE_LOG(LogTemp, Warning, TEXT("DOOR CLOSING"));
	}
}

void ARF_InteractiveDoor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	const FRotator CurrentRotation = DoorPivot->GetRelativeRotation();
	const FRotator NewRotation = FMath::RInterpTo(
		CurrentRotation,
		TargetRotation,
		DeltaTime,
		DoorSpeed
	);

	DoorPivot->SetRelativeRotation(NewRotation);
}

bool ARF_InteractiveDoor::IsDoorOpen() const
{
	return bIsOpen;
}

void ARF_InteractiveDoor::Interact_Implementation(AActor* InteractingActor)
{
	// 1. Check Keycard requirement
	if (bRequiresKeycard)
	{
		ARF_PlayerCharacter* Player = Cast<ARF_PlayerCharacter>(InteractingActor);

		if (!Player || !Player->HasSecurityKeycard())
		{
			UE_LOG(LogTemp, Warning, TEXT("ACCESS DENIED: SECURITY KEYCARD REQUIRED"));
			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, TEXT("ACCESS DENIED: SECURITY KEYCARD REQUIRED"));
			}
			return;
		}
	}

	// 2. Check Facility Power requirement
	if (bRequiresPower)
	{
		ARF_FacilityManager* FacilityManager = Cast<ARF_FacilityManager>(
			UGameplayStatics::GetActorOfClass(GetWorld(), ARF_FacilityManager::StaticClass())
			);

		if (!FacilityManager || !FacilityManager->IsPowerOn())
		{
			UE_LOG(LogTemp, Warning, TEXT("ACCESS DENIED: FACILITY POWER IS OFF"));
			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, TEXT("ACCESS DENIED: FACILITY POWER IS OFF"));
			}
			return;
		}
	}

	ARF_ObjectiveManager* ObjectiveManager = Cast<ARF_ObjectiveManager>(
		UGameplayStatics::GetActorOfClass(GetWorld(), ARF_ObjectiveManager::StaticClass())
		);

	// 3. Enforce strict step-by-step objective order if RequiredObjectiveName is set
	const FString ReqObj = RequiredObjectiveName.TrimStartAndEnd();
	if (!ReqObj.IsEmpty() && ObjectiveManager)
	{
		const FString CurrentObj = ObjectiveManager->GetCurrentObjectiveName().TrimStartAndEnd();
		if (!ObjectiveManager->IsObjectiveActive() || !CurrentObj.Equals(ReqObj, ESearchCase::IgnoreCase))
		{
			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(-1, 4.0f, FColor::Red,
					FString::Printf(TEXT("DOOR LOCKED! Complete objective: %s"), *ReqObj));
			}
			return;
		}
	}

	// 4. Final Exit Door Access Check (also allows "Use the Exit Lift" once Terminal 2 is used)
	if (bIsExitDoor)
	{
		ARF_FacilityManager* FacilityManager = Cast<ARF_FacilityManager>(
			UGameplayStatics::GetActorOfClass(GetWorld(), ARF_FacilityManager::StaticClass())
			);

		const bool bPowerDone = (FacilityManager && FacilityManager->IsPowerOn());
		const FString CurrentObj = ObjectiveManager ? ObjectiveManager->GetCurrentObjectiveName().TrimStartAndEnd() : TEXT("");
		const bool bEscapeObjActive = (
			CurrentObj.Equals(TEXT("Escape the Facility"), ESearchCase::IgnoreCase) ||
			CurrentObj.Equals(TEXT("Use the Exit Lift"), ESearchCase::IgnoreCase)
			);

		if (!bPowerDone || !bEscapeObjActive)
		{
			UE_LOG(LogTemp, Warning, TEXT("EXIT LOCKED: RESTORE FACILITY POWER FIRST"));
			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, TEXT("EXIT LOCKED: RESTORE FACILITY POWER FIRST"));
			}
			return;
		}

		UE_LOG(LogTemp, Warning, TEXT("EXIT ACCESS GRANTED"));
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, TEXT("EXIT ACCESS GRANTED"));
		}
	}

	// 5. All requirements met — open/close door
	UE_LOG(LogTemp, Warning, TEXT("ACCESS GRANTED"));
	ToggleDoor();

	// 6. Advance objective if NextObjectiveTitle is set and door just opened
	const FString NextTitle = NextObjectiveTitle.TrimStartAndEnd();
	if (bIsOpen && ObjectiveManager && !NextTitle.IsEmpty())
	{
		ObjectiveManager->CompleteObjective();
		ObjectiveManager->ActivateObjective(NextTitle, NextObjectiveDescription);
		NextObjectiveTitle.Empty(); // Prevent re-triggering if closed and reopened
	}
}







