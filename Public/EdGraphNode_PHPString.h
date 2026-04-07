#pragma once

#include "CoreMinimal.h"
#include "EdGraphNode_PHPBase.h"
#include "EdGraphNode_PHPString.generated.h"

UCLASS()
class UNREALTRANSPILATOR_API UEdGraphNode_PHPString : public UEdGraphNode_PHPBase
{
	GENERATED_BODY()

public:

#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif

	// La valeur texte que l'utilisateur pourra modifier
	UPROPERTY(EditAnywhere, Category = "PHP Data")
	FString TextValue = "Hello World";

	virtual void AllocateDefaultPins() override;
	virtual FText GetNodeTitle(ENodeTitleType::Type TitleType) const override;
	virtual FLinearColor GetNodeTitleColor() const override;
	virtual FString GeneratePHPCode(UEdGraphPin* FromPin = nullptr) override;
};