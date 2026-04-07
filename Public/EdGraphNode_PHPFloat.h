#pragma once

#include "CoreMinimal.h"
#include "EdGraphNode_PHPBase.h"
#include "EdGraphNode_PHPFloat.generated.h"

UCLASS()
class UNREALTRANSPILATOR_API UEdGraphNode_PHPFloat : public UEdGraphNode_PHPBase
{
	GENERATED_BODY()

public:
	// La valeur modifiable dans les détails
	UPROPERTY(EditAnywhere, Category = "PHP Data")
	float FloatValue = 0.0f;

	virtual void AllocateDefaultPins() override;
	virtual FText GetNodeTitle(ENodeTitleType::Type TitleType) const override;
	virtual FLinearColor GetNodeTitleColor() const override;
	virtual FString GeneratePHPCode(UEdGraphPin* FromPin = nullptr) override;

#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif
};