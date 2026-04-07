#pragma once

#include "CoreMinimal.h"
#include "EdGraphNode_PHPBase.h"
#include "EdGraphNode_PHPEcho.generated.h"

UCLASS()
class UNREALTRANSPILATOR_API UEdGraphNode_PHPEcho : public UEdGraphNode_PHPBase
{
	GENERATED_BODY()

public:
	// Fonction primordiale : c'est ici qu'on crée les pins (les connecteurs)
	virtual void AllocateDefaultPins() override;

	// Le titre du nœud
	virtual FText GetNodeTitle(ENodeTitleType::Type TitleType) const override;

	// Une petite couleur pour le rendre joli
	virtual FLinearColor GetNodeTitleColor() const override;

	virtual FString GeneratePHPCode(UEdGraphPin* FromPin = nullptr) override;
};