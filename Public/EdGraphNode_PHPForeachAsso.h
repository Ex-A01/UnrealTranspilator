#pragma once

#include "CoreMinimal.h"
#include "EdGraphNode_PHPBase.h"
#include "EdGraphNode_PHPForeachAsso.generated.h"

UCLASS()
class UNREALTRANSPILATOR_API UEdGraphNode_PHPForeachAsso : public UEdGraphNode_PHPBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "PHP Foreach Associatif")
	FString KeyName = "key";

	UPROPERTY(EditAnywhere, Category = "PHP Foreach Associatif")
	FString ValueName = "value";

	virtual void AllocateDefaultPins() override;
	virtual FText GetNodeTitle(ENodeTitleType::Type TitleType) const override;
	virtual FLinearColor GetNodeTitleColor() const override;
	virtual FString GeneratePHPCode(UEdGraphPin* FromPin = nullptr) override;
};