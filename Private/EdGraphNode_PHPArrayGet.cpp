#include "EdGraphNode_PHPArrayGet.h"

void UEdGraphNode_PHPArrayGet::AllocateDefaultPins()
{
	CreatePin(EGPD_Output, FName("wildcard"), FName("Array"));
	CreatePin(EGPD_Input, FName("Int"), FName("Index"));

	CreatePin(EGPD_Output, FName("wildcard"), FName("Item"));
}

FText UEdGraphNode_PHPArrayGet::GetNodeTitle(ENodeTitleType::Type TitleType) const
{
	return FText::FromString("Array Get");
}

FLinearColor UEdGraphNode_PHPArrayGet::GetNodeTitleColor() const
{
	return FLinearColor(0.8f, 0.2f, 0.5f);
}

FString UEdGraphNode_PHPArrayGet::GeneratePHPCode(UEdGraphPin* FromPin)
{
	FString TargetArray = GetConnectedPinValue(FName("Array"));
	FString TargetIndex = GetConnectedPinValue(FName("Index"));

	if (TargetArray == "null" || TargetArray.IsEmpty()) TargetArray = "$emptyArray";
	if (TargetIndex == "null" || TargetIndex.IsEmpty()) TargetIndex = "0";

	// Génère : $monTableau[0]
	return FString::Printf(TEXT("%s[%s]"), *TargetArray, *TargetIndex);
}