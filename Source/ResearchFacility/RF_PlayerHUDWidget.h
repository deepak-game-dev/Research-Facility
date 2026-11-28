#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RF_PlayerHUDWidget.generated.h"

class UProgressBar;
class UTextBlock;
class UImage;

UCLASS()
class RESEARCHFACILITY_API URF_PlayerHUDWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

public:
	
	UPROPERTY(meta = (BindWidgetOptional))
		UProgressBar* PB_PlayerHealth;

	UPROPERTY(meta = (BindWidgetOptional))
		UTextBlock* TXT_HealthValue;

	UPROPERTY(meta = (BindWidgetOptional))
		UTextBlock* TXT_CurrentAmmo;

	UPROPERTY(meta = (BindWidgetOptional))
		UTextBlock* TXT_ReserveAmmo;

	UPROPERTY(meta = (BindWidgetOptional))
		UImage* IMG_Keycard;

	UPROPERTY(meta = (BindWidgetOptional))
		UTextBlock* TXT_Keycard;

	UPROPERTY(meta = (BindWidgetOptional))
		UTextBlock* TXT_Objective;

	UPROPERTY(meta = (BindWidgetOptional))
		UTextBlock* TXT_InteractionPrompt;

	UPROPERTY(meta = (BindWidgetOptional))
		UTextBlock* TXT_ObjectiveDescription;


	
	UFUNCTION(BlueprintCallable, Category = "HUD")
		void UpdateHealthDisplay(float CurrentHealth, float MaxHealth);

	
	UFUNCTION(BlueprintCallable, Category = "HUD")
		void UpdateAmmoDisplay(int32 CurrentAmmo, int32 ReserveAmmo);

	
	UFUNCTION(BlueprintCallable, Category = "HUD")
		void UpdateKeycardDisplay(bool bHasKeycard);


	UFUNCTION(BlueprintCallable, Category = "HUD")
		void SetInteractionPrompt(bool bVisible, const FString& PromptText = TEXT("Press E to Interact"));

	
	UFUNCTION(BlueprintCallable, Category = "HUD")
		void UpdateObjectiveDisplay(const FString& ObjectiveName, const FString& ObjectiveDescription = TEXT(""));

};

