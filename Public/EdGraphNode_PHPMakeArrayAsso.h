#pragma once

#include "CoreMinimal.h"
#include "EdGraphNode_PHPBase.h"
#include "EdGraphNode_PHPMakeArrayAsso.generated.h"

UCLASS()
class UNREALTRANSPILATOR_API UEdGraphNode_PHPMakeArrayAsso : public UEdGraphNode_PHPBase
{
	GENERATED_BODY()

public:
	// Nombre de paires Clé/Valeur
	UPROPERTY(EditAnywhere, Category = "PHP Array", meta = (ClampMin = "0"))
	int32 NumElements = 2;

	virtual void AllocateDefaultPins() override;
	virtual FText GetNodeTitle(ENodeTitleType::Type TitleType) const override;
	virtual FLinearColor GetNodeTitleColor() const override;
	virtual FString GeneratePHPCode(UEdGraphPin* FromPin = nullptr) override;

#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif
};