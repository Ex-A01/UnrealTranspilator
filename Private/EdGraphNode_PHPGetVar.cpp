#include "EdGraphNode_PHPGetVar.h"

void UEdGraphNode_PHPGetVar::AllocateDefaultPins()
{
	// Uniquement un Pin de sortie Wildcard
	CreatePin(EGPD_Output, FName("wildcard"), FName("Value"));
}

FText UEdGraphNode_PHPGetVar::GetNodeTitle(ENodeTitleType::Type TitleType) const
{
	return FText::FromString(FString::Printf(TEXT("Get $%s"), *VariableName));
}

FLinearColor UEdGraphNode_PHPGetVar::GetNodeTitleColor() const
{
	return FLinearColor(0.0f, 0.4f, 0.3f); // Vert un peu plus foncé
}

FString UEdGraphNode_PHPGetVar::GeneratePHPCode(UEdGraphPin* FromPin)
{
	// Ce nœud ne fait que cracher le nom de la variable !
	return FString::Printf(TEXT("$%s"), *VariableName);
}

#if WITH_EDITOR
void UEdGraphNode_PHPGetVar::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);
	if (GetGraph()) GetGraph()->NotifyNodeChanged(this);
}
#endif