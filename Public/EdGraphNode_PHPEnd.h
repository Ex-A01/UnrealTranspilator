#pragma once

#include "CoreMinimal.h"
#include "EdGraphNode_PHPBase.h"
#include "EdGraphNode_PHPEnd.generated.h"

UCLASS()
class UNREALTRANSPILATOR_API UEdGraphNode_PHPEnd : public UEdGraphNode_PHPBase
{
	GENERATED_BODY()

public:
	virtual void AllocateDefaultPins() override;
	virtual FText GetNodeTitle(ENodeTitleType::Type TitleType) const override;
	virtual FLinearColor GetNodeTitleColor() const override;
	virtual FString GeneratePHPCode(UEdGraphPin* FromPin = nullptr) override { return TEXT(""); }
};