#pragma once

#include "CoreMinimal.h"
#include "EdGraphNode_PHPBase.h"
#include "EdGraphNode_PHPGetVar.generated.h"

UCLASS()
class UNREALTRANSPILATOR_API UEdGraphNode_PHPGetVar : public UEdGraphNode_PHPBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "Variable PHP")
	FString VariableName = "maVariable";

	virtual void AllocateDefaultPins() override;
	virtual FText GetNodeTitle(ENodeTitleType::Type TitleType) const override;
	virtual FLinearColor GetNodeTitleColor() const override;
	virtual FString GeneratePHPCode(UEdGraphPin* FromPin = nullptr) override;

#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif
};