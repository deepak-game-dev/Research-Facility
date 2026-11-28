
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RF_WeaponBase.generated.h"

class UStaticMeshComponent;
class ARF_PlayerCharacter;
class USoundBase;
class UParticleSystem;

UCLASS()
class RESEARCHFACILITY_API ARF_WeaponBase : public AActor
{
    GENERATED_BODY()

public:

    ARF_WeaponBase();

protected:

    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
        UStaticMeshComponent* WeaponMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
        USceneComponent* MuzzlePoint;


    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
        float Damage = 25.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
        float WeaponRange = 10000.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
        float FireInterval = 0.25f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ammo")
        int32 MagazineCapacity = 30;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ammo")
        int32 CurrentAmmo = 30;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ammo")
        int32 ReserveAmmo = 90;


    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Reload")
        float ReloadDuration = 2.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Reload")
        bool bIsReloading = false;


    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Effects")
        USoundBase* FireSound;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Effects")
        UParticleSystem* MuzzleFlash;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Effects")
        USoundBase* ReloadSound;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Effects")
        UParticleSystem* ImpactEffect;

    float LastFireTime;

    FTimerHandle ReloadTimerHandle;

    void FinishReload();

public:


    void FireWeapon(ARF_PlayerCharacter* Player);


    void ReloadWeapon();


    UFUNCTION(BlueprintPure, Category = "Weapon")
        int32 GetCurrentAmmo() const;

    UFUNCTION(BlueprintPure, Category = "Weapon")
        int32 GetReserveAmmo() const;

    UFUNCTION(BlueprintPure, Category = "Weapon")
        bool IsReloading() const;
};
