#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RF_EnemyHealthWidget.generated.h"

class UProgressBar;
class UTextBlock;

UCLASS()
class RESEARCHFACILITY_API URF_EnemyHealthWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	
	UPROPERTY(meta = (BindWidgetOptional))
		UProgressBar* PB_EnemyHealth;

	UPROPERTY(meta = (BindWidgetOptional))
		UTextBlock* TXT_EnemyName;

	UFUNCTION(BlueprintCallable, Category = "Enemy UI")
		void UpdateEnemyHealth(float CurrentHealth, float MaxHealth);

	UFUNCTION(BlueprintCallable, Category = "Enemy UI")
		void SetEnemyName(const FString& NewName);
};

