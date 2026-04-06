#include "EdGraphNode_PHPBegin.h"

void UEdGraphNode_PHPBegin::AllocateDefaultPins()
{
	// Uniquement un pin de sortie pour commencer le flux d'exécution
	CreatePin(EGPD_Output, FName("Exec"), FName("Out"));
}

FText UEdGraphNode_PHPBegin::GetNodeTitle(ENodeTitleType::Type TitleType) const
{
	return FText::FromString("PHP : Begin");
}

FLinearColor UEdGraphNode_PHPBegin::GetNodeTitleColor() const
{
	return FLinearColor(0.8f, 0.1f, 0.1f); // Rouge foncé pour marquer le point de départ
}