#pragma once

#include "CoreMinimal.h"
#include "EdGraphNode_PHPBase.h"
#include "EdGraphNode_PHPInclude.generated.h"

class UPHPGraphAsset;

UCLASS()
class UNREALTRANSPILATOR_API UEdGraphNode_PHPInclude : public UEdGraphNode_PHPBase
{
	GENERATED_BODY()

public:
	// L'asset qu'on souhaite inclure (éditable dans les détails)
	UPROPERTY(EditAnywhere, Category = "PHP Include")
	TObjectPtr<UPHPGraphAsset> ScriptToInclude;

	virtual void AllocateDefaultPins() override;
	virtual FText GetNodeTitle(ENodeTitleType::Type TitleType) const override;
	virtual FLinearColor GetNodeTitleColor() const override;
	virtual FString GeneratePHPCode(UEdGraphPin* FromPin = nullptr) override;

#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif
};