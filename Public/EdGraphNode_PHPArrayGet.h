#pragma once

#include "CoreMinimal.h"
#include "EdGraphNode_PHPBase.h"
#include "EdGraphNode_PHPArrayGet.generated.h"

UCLASS()
class UNREALTRANSPILATOR_API UEdGraphNode_PHPArrayGet : public UEdGraphNode_PHPBase
{
	GENERATED_BODY()

public:
	virtual void AllocateDefaultPins() override;
	virtual FText GetNodeTitle(ENodeTitleType::Type TitleType) const override;
	virtual FLinearColor GetNodeTitleColor() const override;
	virtual FString GeneratePHPCode(UEdGraphPin* FromPin = nullptr) override;
};