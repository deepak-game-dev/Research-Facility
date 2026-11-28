
#include "RF_PlayerCharacter.h"
#include "RF_HealthComponent.h"
#include "RF_WeaponBase.h"
#include "InputCoreTypes.h"

#include "GameFramework/Controller.h"
#include "GameFramework/PlayerController.h"
#include "Components/InputComponent.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Math/RotationMatrix.h"

#include "Animation/AnimMontage.h"
#include "Sound/SoundBase.h"
#include "Kismet/GameplayStatics.h"
#include "Components/CapsuleComponent.h"
#include "RF_InteractInterface.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/PlayerController.h"
#include "DrawDebugHelpers.h"
#include "RF_PlayerHUDWidget.h"
#include "RF_ObjectiveManager.h"
#include "GameFramework/CharacterMovementComponent.h"

ARF_PlayerCharacter::ARF_PlayerCharacter()
{
    PrimaryActorTick.bCanEverTick = true;


    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(
        TEXT("CameraBoom")
        );

    CameraBoom->SetupAttachment(RootComponent);

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(
        TEXT("FollowCamera")
        );

    FollowCamera->SetupAttachment(
        CameraBoom,
        USpringArmComponent::SocketName
    );

 
    CameraBoom->TargetArmLength = 250.0f;
    CameraBoom->SetRelativeLocation(
        FVector(0.0f, 0.0f, 60.0f)
    );

    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->bDoCollisionTest = true;

    FollowCamera->bUsePawnControlRotation = false;

    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

   
    GetCharacterMovement()->bOrientRotationToMovement = true;

    GetCharacterMovement()->RotationRate =
        FRotator(0.0f, 540.0f, 0.0f);


    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
    GetCharacterMovement()->JumpZVelocity = 600.0f;
    GetCharacterMovement()->AirControl = 0.35f;
    GetCharacterMovement()->GravityScale = 1.0f;


    HealthComponent =
        CreateDefaultSubobject<URF_HealthComponent>(
            TEXT("HealthComponent")
            );

 
    EquippedWeapon = nullptr;
    bIsDead = false;
}


void ARF_PlayerCharacter::BeginPlay()
{
    Super::BeginPlay();

    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;

 
    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        PC->SetInputMode(FInputModeGameOnly());
        PC->bShowMouseCursor = false;
    }

 
    if (HealthComponent)
    {
        HealthComponent->OnHealthChanged.AddDynamic(
            this,
            &ARF_PlayerCharacter::HandleHealthChanged
        );

        HealthComponent->OnDeath.AddDynamic(
            this,
            &ARF_PlayerCharacter::HandleDeath
        );
    }


    SpawnDefaultWeapon();

 
    if (IsLocallyControlled() && PlayerHUDClass)
    {
        APlayerController* PC = Cast<APlayerController>(GetController());
        if (PC)
        {
            PlayerHUDInstance = CreateWidget<URF_PlayerHUDWidget>(PC, PlayerHUDClass);
            if (PlayerHUDInstance)
            {
                PlayerHUDInstance->AddToViewport();

          
                if (HealthComponent)
                {
                    PlayerHUDInstance->UpdateHealthDisplay(
                        HealthComponent->GetCurrentHealth(),
                        HealthComponent->GetMaxHealth()
                    );
                }
                RefreshAmmoHUD();
                PlayerHUDInstance->UpdateKeycardDisplay(bHasSecurityKeycard);

              
                ARF_ObjectiveManager* ObjMgr = Cast<ARF_ObjectiveManager>(
                    UGameplayStatics::GetActorOfClass(GetWorld(), ARF_ObjectiveManager::StaticClass())
                    );
                if (ObjMgr)
                {
                    ObjMgr->OnObjectiveUpdated.AddDynamic(this, &ARF_PlayerCharacter::HandleObjectiveUpdated);
                    if (ObjMgr->IsObjectiveActive())
                    {
                        HandleObjectiveUpdated(ObjMgr->GetCurrentObjectiveName(), ObjMgr->GetCurrentObjectiveDescription());
                    }
                }
            }
        }
    }
}



void ARF_PlayerCharacter::SetupPlayerInputComponent(
    UInputComponent* PlayerInputComponent
)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

   
    PlayerInputComponent->BindAxis(
        "MoveForward",
        this,
        &ARF_PlayerCharacter::MoveForward
    );

    PlayerInputComponent->BindAxis(
        "MoveRight",
        this,
        &ARF_PlayerCharacter::MoveRight
    );

  
    PlayerInputComponent->BindAxis(
        "Turn",
        this,
        &ARF_PlayerCharacter::Turn
    );

    PlayerInputComponent->BindAxis(
        "LookUp",
        this,
        &ARF_PlayerCharacter::LookUp
    );


    PlayerInputComponent->BindAction(
        "Jump",
        IE_Pressed,
        this,
        &ARF_PlayerCharacter::StartJump
    );

    PlayerInputComponent->BindAction(
        "Jump",
        IE_Released,
        this,
        &ARF_PlayerCharacter::EndJump
    );

   
    PlayerInputComponent->BindAction(
        "Sprint",
        IE_Pressed,
        this,
        &ARF_PlayerCharacter::StartSprint
    );

    PlayerInputComponent->BindAction(
        "Sprint",
        IE_Released,
        this,
        &ARF_PlayerCharacter::EndSprint
    );

   
    PlayerInputComponent->BindAction(
        "Fire",
        IE_Pressed,
        this,
        &ARF_PlayerCharacter::StartFire
    );

    
    PlayerInputComponent->BindAction(
        "Reload",
        IE_Pressed,
        this,
        &ARF_PlayerCharacter::ReloadWeapon
    );
    
    PlayerInputComponent->BindAction(
        "Aim",
        IE_Pressed,
        this,
        &ARF_PlayerCharacter::StartAim
    );

    PlayerInputComponent->BindAction(
        "Aim",
        IE_Released,
        this,
        &ARF_PlayerCharacter::StopAim
    );
    PlayerInputComponent->BindAction(
        "Interact",
        IE_Pressed,
        this,
        &ARF_PlayerCharacter::TryInteract
    );
   
}


void ARF_PlayerCharacter::MoveForward(float Value)
{
    if (bIsDead || Controller == nullptr || Value == 0.0f)
    {
        return;
    }

    const FRotator ControlRotation =
        Controller->GetControlRotation();

    const FRotator YawRotation(
        0.0f,
        ControlRotation.Yaw,
        0.0f
    );

    const FVector Direction =
        FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

    AddMovementInput(Direction, Value);
}

void ARF_PlayerCharacter::MoveRight(float Value)
{
    if (bIsDead || Controller == nullptr || Value == 0.0f)
    {
        return;
    }

    const FRotator ControlRotation =
        Controller->GetControlRotation();

    const FRotator YawRotation(
        0.0f,
        ControlRotation.Yaw,
        0.0f
    );

    const FVector Direction =
        FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

    AddMovementInput(Direction, Value);

}


void ARF_PlayerCharacter::Turn(float Value)
{
    AddControllerYawInput(Value);
}


void ARF_PlayerCharacter::LookUp(float Value)
{
    AddControllerPitchInput(Value);
}

void ARF_PlayerCharacter::StartJump()
{
    if (!bIsDead)
    {
        Jump();
    }
}


void ARF_PlayerCharacter::EndJump()
{
    StopJumping();
}


void ARF_PlayerCharacter::StartSprint()
{
    if (!bIsDead)
    {
        GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
    }
}

void ARF_PlayerCharacter::EndSprint()
{
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}


float ARF_PlayerCharacter::TakeDamage(
    float DamageAmount,
    FDamageEvent const& DamageEvent,
    AController* EventInstigator,
    AActor* DamageCauser
)
{
    const float ActualDamage = Super::TakeDamage(
        DamageAmount,
        DamageEvent,
        EventInstigator,
        DamageCauser
    );

    if (ActualDamage > 0.0f && HealthComponent && !bIsDead)
    {
        HealthComponent->ApplyDamage(ActualDamage);
    }

    return ActualDamage;
}

void ARF_PlayerCharacter::ApplyHealing(float HealAmount)
{
    if (bIsDead || HealthComponent == nullptr)
    {
        return;
    }

    HealthComponent->Heal(HealAmount);
}


void ARF_PlayerCharacter::HandleHealthChanged(float CurrentHealth, float MaxHealth)
{
    if (PlayerHUDInstance)
    {
        PlayerHUDInstance->UpdateHealthDisplay(CurrentHealth, MaxHealth);
    }
}


void ARF_PlayerCharacter::SpawnDefaultWeapon()
{
    if (!DefaultWeaponClass || EquippedWeapon != nullptr)
    {
        return;
    }

    FActorSpawnParameters SpawnParams;

    SpawnParams.Owner = this;
    SpawnParams.Instigator = this;

    ARF_WeaponBase* NewWeapon =
        GetWorld()->SpawnActor<ARF_WeaponBase>(
            DefaultWeaponClass,
            GetActorLocation(),
            GetActorRotation(),
            SpawnParams
            );

    if (NewWeapon)
    {
        EquipWeapon(NewWeapon);
    }
}

void ARF_PlayerCharacter::EquipWeapon(
    ARF_WeaponBase* NewWeapon
)
{
    if (bIsDead || NewWeapon == nullptr)
    {
        return;
    }

    if (EquippedWeapon && EquippedWeapon != NewWeapon)
    {
        UnequipWeapon();
    }

    EquippedWeapon = NewWeapon;

    NewWeapon->SetOwner(this);

    NewWeapon->AttachToComponent(
        GetMesh(),
        FAttachmentTransformRules::SnapToTargetNotIncludingScale,
        WeaponAttachSocketName
    );

    RefreshAmmoHUD();
}


void ARF_PlayerCharacter::UnequipWeapon()
{
    if (EquippedWeapon)
    {
        EquippedWeapon->DetachFromActor(
            FDetachmentTransformRules::KeepWorldTransform
        );

        EquippedWeapon = nullptr;
    }

    RefreshAmmoHUD();
}


void ARF_PlayerCharacter::StartFire()
{
    
    if (bIsDead || EquippedWeapon == nullptr || EquippedWeapon->IsHidden())
    {
        return;
    }

    EquippedWeapon->FireWeapon(this);
    RefreshAmmoHUD();
}



void ARF_PlayerCharacter::ReloadWeapon()
{
    if (bIsDead || EquippedWeapon == nullptr)
    {
        return;
    }

    EquippedWeapon->ReloadWeapon();
    RefreshAmmoHUD();
}


void ARF_PlayerCharacter::RefreshAmmoHUD()
{
    if (!PlayerHUDInstance)
    {
        return;
    }

    if (EquippedWeapon)
    {
        PlayerHUDInstance->UpdateAmmoDisplay(
            EquippedWeapon->GetCurrentAmmo(),
            EquippedWeapon->GetReserveAmmo()
        );
    }
    else
    {
        PlayerHUDInstance->UpdateAmmoDisplay(0, 0);
    }
}

void ARF_PlayerCharacter::StartAim()
{
    if (bIsDead || FollowCamera == nullptr)
    {
        return;
    }

    FollowCamera->SetFieldOfView(60.0f);
}


void ARF_PlayerCharacter::StopAim()
{
    if (FollowCamera == nullptr)
    {
        return;
    }

    FollowCamera->SetFieldOfView(90.0f);
}


void ARF_PlayerCharacter::HandleDeath()
{
    if (bIsDead)
    {
        return;
    }

    bIsDead = true;

   
    GetCharacterMovement()->StopMovementImmediately();
    GetCharacterMovement()->DisableMovement();
    StopJumping();

    
    UnequipWeapon();

   
    GetMesh()->SetCollisionProfileName(TEXT("Ragdoll"));
    GetMesh()->SetAllBodiesSimulatePhysics(true);
    GetMesh()->SetSimulatePhysics(true);
    GetMesh()->WakeAllRigidBodies();

  
    GetCapsuleComponent()->SetCollisionEnabled(
        ECollisionEnabled::NoCollision
    );

    UE_LOG(LogTemp, Warning, TEXT("PLAYER DIED - RAGDOLL ENABLED"));
    
    if (IsLocallyControlled() && DeathScreenClass && !DeathScreenInstance)
    {
        APlayerController* PC = Cast<APlayerController>(GetController());
        if (PC)
        {
            DeathScreenInstance = CreateWidget<UUserWidget>(PC, DeathScreenClass);
            if (DeathScreenInstance)
            {
                DeathScreenInstance->AddToViewport(10);

                FInputModeUIOnly InputMode;
                InputMode.SetWidgetToFocus(DeathScreenInstance->TakeWidget());
                PC->SetInputMode(InputMode);
                PC->bShowMouseCursor = true;
            }
        }
    }

}


void ARF_PlayerCharacter::RestartLevel()
{
    if (!GetWorld())
    {
        return;
    }

    const FName CurrentLevelName =
        FName(*GetWorld()->GetName());

    UGameplayStatics::OpenLevel(
        this,
        CurrentLevelName
    );
}


bool ARF_PlayerCharacter::IsPlayerDead() const
{
    return bIsDead;
}


void ARF_PlayerCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (bIsDead || !PlayerHUDInstance)
    {
        return;
    }

    UpdateInteractionPrompt();
    RefreshAmmoHUD();

    ARF_ObjectiveManager* ObjMgr = Cast<ARF_ObjectiveManager>(
        UGameplayStatics::GetActorOfClass(GetWorld(), ARF_ObjectiveManager::StaticClass())
        );
    if (ObjMgr && ObjMgr->IsObjectiveActive())
    {
        PlayerHUDInstance->UpdateObjectiveDisplay(ObjMgr->GetCurrentObjectiveName());
    }
}

void ARF_PlayerCharacter::UpdateInteractionPrompt()
{
    APlayerController* PlayerController = Cast<APlayerController>(GetController());
    if (!PlayerController || !PlayerHUDInstance)
    {
        return;
    }

    FVector CameraLocation;
    FRotator CameraRotation;
    PlayerController->GetPlayerViewPoint(CameraLocation, CameraRotation);

    const FVector Start = CameraLocation;
    const FVector End = Start + (CameraRotation.Vector() * 500.0f);

    FHitResult HitResult;
    FCollisionQueryParams QueryParams;
    QueryParams.AddIgnoredActor(this);

    const bool bHit = GetWorld()->LineTraceSingleByChannel(
        HitResult,
        Start,
        End,
        ECC_Visibility,
        QueryParams
    );

    AActor* HitActor = bHit ? HitResult.GetActor() : nullptr;

    if (HitActor && HitActor->GetClass()->ImplementsInterface(URF_InteractInterface::StaticClass()))
    {
        FString PromptLabel = TEXT("Press E to Interact");

        if (HitActor->GetName().Contains(TEXT("Door")))
        {
            PromptLabel = TEXT("Press E to Open Door");
        }
        else if (HitActor->GetName().Contains(TEXT("Keycard")))
        {
            PromptLabel = TEXT("Press E to Collect Keycard");
        }
        else if (HitActor->GetName().Contains(TEXT("Terminal")))
        {
            PromptLabel = TEXT("Press E to Access Terminal");
        }
        else if (HitActor->GetName().Contains(TEXT("Power")) || HitActor->GetName().Contains(TEXT("Generator")))
        {
            PromptLabel = TEXT("Press E to Restore Power");
        }
        else if (HitActor->GetName().Contains(TEXT("Elevator")))
        {
            PromptLabel = TEXT("Press E to Activate Elevator");
        }

        PlayerHUDInstance->SetInteractionPrompt(true, PromptLabel);
    }
    else
    {
        PlayerHUDInstance->SetInteractionPrompt(false);
    }
}

void ARF_PlayerCharacter::TryInteract()
{
    if (bIsDead)
    {
        return;
    }

    APlayerController* PlayerController =
        Cast<APlayerController>(GetController());

    if (!PlayerController)
    {
        return;
    }

    FVector CameraLocation;
    FRotator CameraRotation;

    PlayerController->GetPlayerViewPoint(
        CameraLocation,
        CameraRotation
    );

    const FVector Start = CameraLocation;
    const FVector End =
        Start + (CameraRotation.Vector() * 500.0f);

    FHitResult HitResult;

    FCollisionQueryParams QueryParams;
    QueryParams.AddIgnoredActor(this);

    const bool bHit = GetWorld()->LineTraceSingleByChannel(
        HitResult,
        Start,
        End,
        ECC_Visibility,
        QueryParams
    );

    if (!bHit)
    {
        return;
    }

    AActor* HitActor = HitResult.GetActor();

    if (HitActor &&
        HitActor->GetClass()->ImplementsInterface(
            URF_InteractInterface::StaticClass()
        ))
    {
        IRF_InteractInterface::Execute_Interact(
            HitActor,
            this
        );

        UE_LOG(
            LogTemp,
            Warning,
            TEXT("INTERACTION SUCCESS: %s"),
            *HitActor->GetName()
        );
    }
}

void ARF_PlayerCharacter::AddSecurityKeycard()
{
    bHasSecurityKeycard = true;

    if (PlayerHUDInstance)
    {
        PlayerHUDInstance->UpdateKeycardDisplay(true);
    }

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("PLAYER INVENTORY: SECURITY KEYCARD ADDED")
    );
}

bool ARF_PlayerCharacter::HasSecurityKeycard() const
{
    return bHasSecurityKeycard;
}
void ARF_PlayerCharacter::HandleObjectiveUpdated(const FString& ObjectiveName, const FString& ObjectiveDescription)
{
    if (PlayerHUDInstance)
    {
        PlayerHUDInstance->UpdateObjectiveDisplay(ObjectiveName, ObjectiveDescription);
    }
}
void ARF_PlayerCharacter::TogglePauseMenu()
{
    if (bIsDead || !PauseMenuClass)
    {
        return;
    }

    APlayerController* PC = Cast<APlayerController>(GetController());
    if (!PC)
    {
        return;
    }

    const bool bCurrentlyPaused = UGameplayStatics::IsGamePaused(GetWorld());

    if (!bCurrentlyPaused)
    {
       
        UGameplayStatics::SetGamePaused(GetWorld(), true);

        if (!PauseMenuInstance)
        {
            PauseMenuInstance = CreateWidget<UUserWidget>(PC, PauseMenuClass);
        }

        if (PauseMenuInstance && !PauseMenuInstance->IsInViewport())
        {
            PauseMenuInstance->AddToViewport(20);
        }

        FInputModeGameAndUI InputMode;
        InputMode.SetWidgetToFocus(PauseMenuInstance->TakeWidget());
        PC->SetInputMode(InputMode);
        PC->bShowMouseCursor = true;
    }
    else
    {
        if (PauseMenuInstance && PauseMenuInstance->IsInViewport())
        {
            PauseMenuInstance->RemoveFromParent();
        }

        UGameplayStatics::SetGamePaused(GetWorld(), false);
        PC->SetInputMode(FInputModeGameOnly());
        PC->bShowMouseCursor = false;
    }
}
