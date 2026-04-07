#pragma once
#include "CoreMinimal.h"
#include "EdGraphNode_PHPBase.h"
#include "EdGraphNode_PHPBranch.generated.h"

UCLASS()
class UNREALTRANSPILATOR_API UEdGraphNode_PHPBranch : public UEdGraphNode_PHPBase
{
	GENERATED_BODY()

public:
	virtual void AllocateDefaultPins() override;
	virtual FText GetNodeTitle(ENodeTitleType::Type TitleType) const override;
	virtual FLinearColor GetNodeTitleColor() const override;

	// Remarque: Son GeneratePHPCode n'est pas utilisé directement car 
	// le Toolkit le gère manuellement, mais on le laisse pour l'héritage.
	virtual FString GeneratePHPCode(UEdGraphPin* FromPin = nullptr) override { return TEXT(""); }
};