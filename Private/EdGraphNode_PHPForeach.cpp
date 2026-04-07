#include "EdGraphNode_PHPForeach.h"

void UEdGraphNode_PHPForeach::AllocateDefaultPins()
{
	CreatePin(EGPD_Input, FName("exec"), FName("In"));
	CreatePin(EGPD_Output, FName("exec"), FName("Loop Body"));
	CreatePin(EGPD_Output, FName("exec"), FName("Completed"));

	// On attrape le pin d'entrée Array et on lui donne l'icône de grille
	UEdGraphPin* ArrayPin = CreatePin(EGPD_Input, FName("wildcard"), FName("Array"));
	ArrayPin->PinType.ContainerType = EPinContainerType::Array;

	CreatePin(EGPD_Output, FName("wildcard"), FName("Value"));
}

FText UEdGraphNode_PHPForeach::GetNodeTitle(ENodeTitleType::Type TitleType) const
{
	return FText::FromString(FString::Printf(TEXT("Foreach (as $%s)"), *ValueName));
}

FLinearColor UEdGraphNode_PHPForeach::GetNodeTitleColor() const
{
	return FLinearColor(0.8f, 0.4f, 0.1f); // Orange
}

FString UEdGraphNode_PHPForeach::GeneratePHPCode(UEdGraphPin* FromPin)
{
	if (FromPin && FromPin->PinName == FName("Value"))
	{
		return FString::Printf(TEXT("$%s"), *ValueName);
	}
	return TEXT("");
}