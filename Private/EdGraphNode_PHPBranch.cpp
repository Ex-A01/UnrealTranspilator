#include "EdGraphNode_PHPBranch.h"

void UEdGraphNode_PHPBranch::AllocateDefaultPins()
{
	// Entrée Exec
	CreatePin(EGPD_Input, FName("exec"), FName("In"));
	// Entrée Condition (ex: booléen)
	CreatePin(EGPD_Input, FName("Boolean"), FName("Condition"));

	// Sorties Exec
	CreatePin(EGPD_Output, FName("exec"), FName("True"));
	CreatePin(EGPD_Output, FName("exec"), FName("False"));
}

FText UEdGraphNode_PHPBranch::GetNodeTitle(ENodeTitleType::Type TitleType) const
{
	return FText::FromString("PHP : Branch (If)");
}

FLinearColor UEdGraphNode_PHPBranch::GetNodeTitleColor() const
{
	return FLinearColor(0.8f, 0.6f, 0.1f); // Orange/Doré
}