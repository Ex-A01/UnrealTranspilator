#pragma once

#include "CoreMinimal.h"
#include "EdGraphNode_PHPBase.h"
#include "EdGraphNode_PHPSetVar.generated.h"

UCLASS()
class UNREALTRANSPILATOR_API UEdGraphNode_PHPSetVar : public UEdGraphNode_PHPBase
{
	GENERATED_BODY()

public:
	// Le nom de la variable sans le '$'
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