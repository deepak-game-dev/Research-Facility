
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "RF_PlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class URF_HealthComponent;
class ARF_WeaponBase;
class UAnimMontage;
class USoundBase;
class URF_PlayerHUDWidget;

UCLASS()
class RESEARCHFACILITY_API ARF_PlayerCharacter : public ACharacter
{
    GENERATED_BODY()

public:

    ARF_PlayerCharacter();
    UFUNCTION(BlueprintCallable, Category = "Interaction")
        void TryInteract();
protected:

    virtual void BeginPlay() override;

    // Movement
    void MoveForward(float Value);
    void MoveRight(float Value);

    // Camera
    void Turn(float Value);
    void LookUp(float Value);

    // Jump
    void StartJump();
    void EndJump();

    // Sprint
    void StartSprint();
    void EndSprint();

    // Combat input
    void StartFire();
    void ReloadWeapon();

    // Aiming
    void StartAim();
    void StopAim();
    // Health events

    UFUNCTION()
        void HandleHealthChanged(float CurrentHealth, float MaxHealth);

    UFUNCTION()
        void HandleDeath();

    // Weapon
    void SpawnDefaultWeapon();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
        bool bHasSecurityKeycard = false;
    // Add under protected: in ARF_PlayerCharacter:
    void UpdateInteractionPrompt();
    UFUNCTION()
        void HandleObjectiveUpdated(const FString& ObjectiveName, const FString& ObjectiveDescription);

public:

    virtual void Tick(float DeltaTime) override;

    virtual void SetupPlayerInputComponent(
        UInputComponent* PlayerInputComponent
    ) override;

    // Unreal damage framework
    virtual float TakeDamage(
        float DamageAmount,
        FDamageEvent const& DamageEvent,
        AController* EventInstigator,
        AActor* DamageCauser
    ) override;

    // Camera components
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
        USpringArmComponent* CameraBoom;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
        UCameraComponent* FollowCamera;

    // Health component
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
        URF_HealthComponent* HealthComponent;

    // Weapon configuration
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
        TSubclassOf<ARF_WeaponBase> DefaultWeaponClass;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
        ARF_WeaponBase* EquippedWeapon;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
        FName WeaponAttachSocketName = TEXT("WeaponSocket");
    // Add under public: in ARF_PlayerCharacter:
    // H1.3 — HUD Widget References
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
        TSubclassOf<URF_PlayerHUDWidget> PlayerHUDClass;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
        URF_PlayerHUDWidget* PlayerHUDInstance;

    UFUNCTION(BlueprintCallable, Category = "UI")
        void RefreshAmmoHUD();

    // Movement settings
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
        float WalkSpeed = 450.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
        float SprintSpeed = 700.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Player")
        bool bIsDead = false;

 
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Animation")
        UAnimMontage* DeathMontage;

   
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Feedback")
        USoundBase* PlayerDamageSound;
 
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
        TSubclassOf<UUserWidget> DeathScreenClass;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
        UUserWidget* DeathScreenInstance;

   
    UFUNCTION(BlueprintCallable, Category = "Health")
        void ApplyHealing(float HealAmount);

    UFUNCTION(BlueprintCallable, Category = "Combat")
        void EquipWeapon(ARF_WeaponBase* NewWeapon);

    UFUNCTION(BlueprintCallable, Category = "Combat")
        void UnequipWeapon();

    UFUNCTION(BlueprintCallable, Category = "Player")
        void RestartLevel();

    UFUNCTION(BlueprintPure, Category = "Player")
        bool IsPlayerDead() const;

    UFUNCTION(BlueprintCallable, Category = "Inventory")
        void AddSecurityKeycard();

    UFUNCTION(BlueprintPure, Category = "Inventory")
        bool HasSecurityKeycard() const;
  
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
        TSubclassOf<UUserWidget> PauseMenuClass;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
        UUserWidget* PauseMenuInstance;

    UFUNCTION(BlueprintCallable, Category = "UI")
        void TogglePauseMenu();

};

