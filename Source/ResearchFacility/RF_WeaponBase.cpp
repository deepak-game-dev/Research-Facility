#include "RF_WeaponBase.h"
#include "RF_PlayerCharacter.h"

#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"
#include "Engine/EngineTypes.h"

#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "Particles/ParticleSystem.h"

#include "TimerManager.h"
#include "GameFramework/DamageType.h"

#include "DrawDebugHelpers.h"
#include "Engine/Engine.h"


ARF_WeaponBase::ARF_WeaponBase()
{
    PrimaryActorTick.bCanEverTick = false;

  
    WeaponMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WeaponMesh"));
    SetRootComponent(WeaponMesh);

  
    WeaponMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    WeaponMesh->SetGenerateOverlapEvents(false);

   
    MuzzlePoint = CreateDefaultSubobject<USceneComponent>(TEXT("MuzzlePoint"));
    MuzzlePoint->SetupAttachment(WeaponMesh);
    MuzzlePoint->SetRelativeLocation(FVector(60.0f, 0.0f, 10.0f)); 

    
    CurrentAmmo = MagazineCapacity;
    ReserveAmmo = 90;

    LastFireTime = -1000.0f;
    bIsReloading = false;
}


void ARF_WeaponBase::BeginPlay()
{
    Super::BeginPlay();

    MagazineCapacity = FMath::Max(1, MagazineCapacity);
    CurrentAmmo = FMath::Clamp(CurrentAmmo, 0, MagazineCapacity);
    ReserveAmmo = FMath::Max(0, ReserveAmmo);
}

void ARF_WeaponBase::FireWeapon(ARF_PlayerCharacter* Player)
{
    if (Player == nullptr ||
        bIsReloading ||
        CurrentAmmo <= 0 ||
        GetWorld() == nullptr)
    {
        return;
    }

    AController* PlayerController = Player->GetController();
    if (PlayerController == nullptr)
    {
        return;
    }

    const float CurrentTime = GetWorld()->GetTimeSeconds();
    if (CurrentTime - LastFireTime < FireInterval)
    {
        return;
    }

    LastFireTime = CurrentTime;

    
    FVector CameraLocation;
    FRotator CameraRotation;
    PlayerController->GetPlayerViewPoint(CameraLocation, CameraRotation);

    const FVector CameraTraceEnd = CameraLocation + (CameraRotation.Vector() * WeaponRange);

    FCollisionQueryParams QueryParams;
    QueryParams.AddIgnoredActor(Player);
    QueryParams.AddIgnoredActor(this);

    FHitResult CameraHit;
    FVector AimTarget = CameraTraceEnd;
    if (GetWorld()->LineTraceSingleByChannel(CameraHit, CameraLocation, CameraTraceEnd, ECC_Visibility, QueryParams))
    {
        AimTarget = CameraHit.ImpactPoint;
    }

   
    const FVector MuzzleStart = MuzzlePoint ? MuzzlePoint->GetComponentLocation() : WeaponMesh->GetComponentLocation();
    const FVector ShotDirection = (AimTarget - MuzzleStart).GetSafeNormal();
    const FVector MuzzleTraceEnd = MuzzleStart + (ShotDirection * WeaponRange);

    FHitResult HitResult;
    const bool bHit = GetWorld()->LineTraceSingleByChannel(
        HitResult,
        MuzzleStart,
        MuzzleTraceEnd,
        ECC_Visibility,
        QueryParams
    );

   

    CurrentAmmo--;

    if (bHit && HitResult.GetActor())
    {
        if (ImpactEffect)
        {
            UGameplayStatics::SpawnEmitterAtLocation(
                GetWorld(),
                ImpactEffect,
                HitResult.ImpactPoint,
                HitResult.ImpactNormal.Rotation()
            );
        }

        UGameplayStatics::ApplyPointDamage(
            HitResult.GetActor(),
            Damage,
            ShotDirection,
            HitResult,
            PlayerController,
            this,
            UDamageType::StaticClass()
        );
    }

  
    if (FireSound)
    {
        UGameplayStatics::PlaySoundAtLocation(this, FireSound, MuzzleStart);
    }

 
    if (MuzzleFlash && MuzzlePoint)
    {
        UGameplayStatics::SpawnEmitterAttached(MuzzleFlash, MuzzlePoint);
    }
}

void ARF_WeaponBase::ReloadWeapon()
{
    if (bIsReloading ||
        CurrentAmmo >= MagazineCapacity ||
        ReserveAmmo <= 0)
    {
        return;
    }

    bIsReloading = true;

    if (ReloadSound)
    {
        UGameplayStatics::PlaySoundAtLocation(this, ReloadSound, GetActorLocation());
    }

    GetWorld()->GetTimerManager().SetTimer(
        ReloadTimerHandle,
        this,
        &ARF_WeaponBase::FinishReload,
        ReloadDuration,
        false
    );
}

void ARF_WeaponBase::FinishReload()
{
    const int32 AmmoNeeded = MagazineCapacity - CurrentAmmo;
    const int32 AmmoToLoad = FMath::Min(AmmoNeeded, ReserveAmmo);

    CurrentAmmo += AmmoToLoad;
    ReserveAmmo -= AmmoToLoad;

    bIsReloading = false;
}

int32 ARF_WeaponBase::GetCurrentAmmo() const { return CurrentAmmo; }
int32 ARF_WeaponBase::GetReserveAmmo() const { return ReserveAmmo; }
bool ARF_WeaponBase::IsReloading() const { return bIsReloading; }


