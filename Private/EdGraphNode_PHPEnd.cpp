#include "EdGraphNode_PHPEnd.h"

void UEdGraphNode_PHPEnd::AllocateDefaultPins()
{
	// Uniquement un pin d'entrée pour terminer le flux
	CreatePin(EGPD_Input, FName("exec"), FName("In"));
}

FText UEdGraphNode_PHPEnd::GetNodeTitle(ENodeTitleType::Type TitleType) const
{
	return FText::FromString("PHP : End");
}

FLinearColor UEdGraphNode_PHPEnd::GetNodeTitleColor() const
{
	return FLinearColor(0.8f, 0.1f, 0.1f); // Rouge foncé également
}