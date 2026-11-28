#include "RF_EnemyHealthWidget.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

void URF_EnemyHealthWidget::UpdateEnemyHealth(float CurrentHealth, float MaxHealth)
{
	if (PB_EnemyHealth)
	{
		const float SafeMax = (MaxHealth > 0.0f) ? MaxHealth : 100.0f;
		const float Percent = FMath::Clamp(CurrentHealth / SafeMax, 0.0f, 1.0f);
		PB_EnemyHealth->SetPercent(Percent);
	}
}

void URF_EnemyHealthWidget::SetEnemyName(const FString& NewName)
{
	if (TXT_EnemyName)
	{
		TXT_EnemyName->SetText(FText::FromString(NewName));
	}
}
