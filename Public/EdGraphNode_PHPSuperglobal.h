#pragma once

#include "CoreMinimal.h"
#include "EdGraphNode_PHPBase.h"
#include "EdGraphNode_PHPSuperglobal.generated.h"

UENUM(BlueprintType)
enum class EPHPSuperglobalType : uint8
{
	GET		UMETA(DisplayName = "$_GET"),
	POST	UMETA(DisplayName = "$_POST"),
	SESSION	UMETA(DisplayName = "$_SESSION"),
	COOKIE	UMETA(DisplayName = "$_COOKIE"),
	SERVER	UMETA(DisplayName = "$_SERVER")
};

UCLASS()
class UNREALTRANSPILATOR_API UEdGraphNode_PHPSuperglobal : public UEdGraphNode_PHPBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "Superglobal")
	EPHPSuperglobalType SuperglobalType = EPHPSuperglobalType::GET;

	virtual void AllocateDefaultPins() override;
	virtual FText GetNodeTitle(ENodeTitleType::Type TitleType) const override;
	virtual FLinearColor GetNodeTitleColor() const override;
	virtual FString GeneratePHPCode(UEdGraphPin* FromPin = nullptr) override;

#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif
};