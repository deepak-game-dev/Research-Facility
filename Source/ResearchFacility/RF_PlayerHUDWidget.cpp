#include "RF_PlayerHUDWidget.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"

void URF_PlayerHUDWidget::NativeConstruct()
{
	Super::NativeConstruct();

	UpdateKeycardDisplay(false);
	SetInteractionPrompt(false);
	UpdateObjectiveDisplay(TEXT("Awaiting Mission"), TEXT("Enter the facility to begin your mission."));
}

void URF_PlayerHUDWidget::UpdateHealthDisplay(float CurrentHealth, float MaxHealth)
{
	const float SafeMax = (MaxHealth > 0.0f) ? MaxHealth : 100.0f;
	const float Percent = FMath::Clamp(CurrentHealth / SafeMax, 0.0f, 1.0f);

	if (PB_PlayerHealth)
	{
		PB_PlayerHealth->SetPercent(Percent);
	}

	if (TXT_HealthValue)
	{
		const int32 HealthPercentInt = FMath::RoundToInt(Percent * 100.0f);
		TXT_HealthValue->SetText(FText::FromString(FString::Printf(TEXT("%d%%"), HealthPercentInt)));
	}
}

void URF_PlayerHUDWidget::UpdateAmmoDisplay(int32 CurrentAmmo, int32 ReserveAmmo)
{
	if (TXT_CurrentAmmo)
	{
		TXT_CurrentAmmo->SetText(FText::AsNumber(FMath::Max(0, CurrentAmmo)));
	}

	if (TXT_ReserveAmmo)
	{
		TXT_ReserveAmmo->SetText(FText::AsNumber(FMath::Max(0, ReserveAmmo)));
	}
}

void URF_PlayerHUDWidget::UpdateKeycardDisplay(bool bHasKeycard)
{
	const ESlateVisibility NewVis = bHasKeycard ? ESlateVisibility::Visible : ESlateVisibility::Hidden;

	if (IMG_Keycard)
	{
		IMG_Keycard->SetVisibility(NewVis);
	}

	if (TXT_Keycard)
	{
		TXT_Keycard->SetVisibility(NewVis);
	}
}

void URF_PlayerHUDWidget::SetInteractionPrompt(bool bVisible, const FString& PromptText)
{
	if (!TXT_InteractionPrompt)
	{
		return;
	}

	if (bVisible)
	{
		TXT_InteractionPrompt->SetText(FText::FromString(PromptText));
		TXT_InteractionPrompt->SetVisibility(ESlateVisibility::Visible);
	}
	else
	{
		TXT_InteractionPrompt->SetVisibility(ESlateVisibility::Hidden);
	}
}



void URF_PlayerHUDWidget::UpdateObjectiveDisplay(const FString& ObjectiveName, const FString& ObjectiveDescription)
{
	if (TXT_Objective)
	{
		const FString FormattedTitle = FString::Printf(TEXT("OBJECTIVE: %s"), *ObjectiveName);
		TXT_Objective->SetText(FText::FromString(FormattedTitle));
	}

	if (TXT_ObjectiveDescription)
	{
		TXT_ObjectiveDescription->SetText(FText::FromString(ObjectiveDescription));
	}
}



