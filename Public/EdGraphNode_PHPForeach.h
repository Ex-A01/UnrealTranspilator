#pragma once

#include "CoreMinimal.h"
#include "EdGraphNode_PHPBase.h"
#include "EdGraphNode_PHPForeach.generated.h"

UCLASS()
class UNREALTRANSPILATOR_API UEdGraphNode_PHPForeach : public UEdGraphNode_PHPBase
{
	GENERATED_BODY()

public:
	// Uniquement la valeur
	UPROPERTY(EditAnywhere, Category = "PHP Foreach")
	FString ValueName = "value";

	virtual void AllocateDefaultPins() override;
	virtual FText GetNodeTitle(ENodeTitleType::Type TitleType) const override;
	virtual FLinearColor GetNodeTitleColor() const override;
	virtual FString GeneratePHPCode(UEdGraphPin* FromPin = nullptr) override;
};