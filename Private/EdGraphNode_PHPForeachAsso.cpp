#include "EdGraphNode_PHPForeachAsso.h"

void UEdGraphNode_PHPForeachAsso::AllocateDefaultPins()
{
	CreatePin(EGPD_Input, FName("exec"), FName("In"));
	CreatePin(EGPD_Output, FName("exec"), FName("Loop Body"));
	CreatePin(EGPD_Output, FName("exec"), FName("Completed"));

	// On utilise le style "Map" (Dictionnaire) pour le tableau associatif
	UEdGraphPin* ArrayPin = CreatePin(EGPD_Input, FName("wildcard"), FName("Array"));
	ArrayPin->PinType.ContainerType = EPinContainerType::Map;

	CreatePin(EGPD_Output, FName("wildcard"), FName("Key"));
	CreatePin(EGPD_Output, FName("wildcard"), FName("Value"));
}

FText UEdGraphNode_PHPForeachAsso::GetNodeTitle(ENodeTitleType::Type TitleType) const
{
	return FText::FromString(FString::Printf(TEXT("Foreach (as $%s => $%s)"), *KeyName, *ValueName));
}

FLinearColor UEdGraphNode_PHPForeachAsso::GetNodeTitleColor() const
{
	return FLinearColor(0.7f, 0.2f, 0.1f); // Un peu plus rouge/sombre pour le distinguer
}

FString UEdGraphNode_PHPForeachAsso::GeneratePHPCode(UEdGraphPin* FromPin)
{
	if (FromPin && FromPin->PinName == FName("Key"))
	{
		return FString::Printf(TEXT("$%s"), *KeyName);
	}
	if (FromPin && FromPin->PinName == FName("Value"))
	{
		return FString::Printf(TEXT("$%s"), *ValueName);
	}
	return TEXT("");
}