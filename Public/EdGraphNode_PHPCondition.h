#pragma once

#include "CoreMinimal.h"
#include "EdGraphNode_PHPBase.h"
#include "EdGraphNode_PHPCondition.generated.h"

UENUM(BlueprintType)
enum class EPHPConditionOperator : uint8
{
	Equal			UMETA(DisplayName = "Égal (==)"),
	NotEqual		UMETA(DisplayName = "Différent (!=)"),
	Greater			UMETA(DisplayName = "Strictement Supérieur (>)"),
	GreaterOrEqual	UMETA(DisplayName = "Supérieur ou Égal (>=)"),
	Less			UMETA(DisplayName = "Strictement Inférieur (<)"),
	LessOrEqual		UMETA(DisplayName = "Inférieur ou Égal (<=)")
};

UCLASS()
class UNREALTRANSPILATOR_API UEdGraphNode_PHPCondition : public UEdGraphNode_PHPBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "Opérateur PHP")
	EPHPConditionOperator Operator = EPHPConditionOperator::Equal;

	virtual void AllocateDefaultPins() override;
	virtual FText GetNodeTitle(ENodeTitleType::Type TitleType) const override;
	virtual FLinearColor GetNodeTitleColor() const override;
	virtual FString GeneratePHPCode(UEdGraphPin* FromPin = nullptr) override;

#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif
};