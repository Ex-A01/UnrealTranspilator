#pragma once

#include "CoreMinimal.h"
#include "EdGraphNode_PHPBase.h"
#include "EdGraphNode_PHPMaths.generated.h"

// L'énumération qui listera nos opérations mathématiques disponibles
UENUM(BlueprintType)
enum class EPHPMathOperation : uint8
{
	Add			UMETA(DisplayName = "Addition (+)"),
	Subtract	UMETA(DisplayName = "Soustraction (-)"),
	Multiply	UMETA(DisplayName = "Multiplication (*)"),
	Divide		UMETA(DisplayName = "Division (/)"),
	Modulo		UMETA(DisplayName = "Modulo (%)")
};

UCLASS()
class UNREALTRANSPILATOR_API UEdGraphNode_PHPMaths : public UEdGraphNode_PHPBase
{
	GENERATED_BODY()

public:
	// La propriété modifiable par l'utilisateur dans l'éditeur (menu déroulant)
	UPROPERTY(EditAnywhere, Category = "Opération PHP")
	EPHPMathOperation Operation = EPHPMathOperation::Add;

	virtual void AllocateDefaultPins() override;
	virtual FText GetNodeTitle(ENodeTitleType::Type TitleType) const override;
	virtual FLinearColor GetNodeTitleColor() const override;
	virtual FString GeneratePHPCode(UEdGraphPin* FromPin = nullptr) override;

#if WITH_EDITOR
	// Permet de mettre à jour le titre du nœud quand on change l'opération dans les détails
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif
};