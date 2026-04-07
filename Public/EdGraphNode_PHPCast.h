#pragma once

#include "CoreMinimal.h"
#include "EdGraphNode_PHPBase.h"
#include "EdGraphNode_PHPCast.generated.h"

// Les types classiques de PHP
UENUM(BlueprintType)
enum class EPHPType : uint8
{
	Int			UMETA(DisplayName = "Integer (int)"),
	Float		UMETA(DisplayName = "Float (float)"),
	String		UMETA(DisplayName = "String (string)"),
	Boolean		UMETA(DisplayName = "Boolean (bool)"),
	Array		UMETA(DisplayName = "Array (array)")
};

UCLASS()
class UNREALTRANSPILATOR_API UEdGraphNode_PHPCast : public UEdGraphNode_PHPBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "PHP Cast")
	EPHPType TargetType = EPHPType::Int;

	virtual void AllocateDefaultPins() override;
	virtual FText GetNodeTitle(ENodeTitleType::Type TitleType) const override;
	virtual FLinearColor GetNodeTitleColor() const override;
	virtual FString GeneratePHPCode(UEdGraphPin* FromPin = nullptr) override;

#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif
};