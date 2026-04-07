#include "EdGraphNode_PHPSetVar.h"

void UEdGraphNode_PHPSetVar::AllocateDefaultPins()
{
	// Le flux d'exécution
	CreatePin(EGPD_Input, FName("exec"), FName("In"));
	CreatePin(EGPD_Output, FName("exec"), FName("Out"));

	// Le Pin "Wildcard" qui accepte n'importe quoi !
	CreatePin(EGPD_Input, FName("wildcard"), FName("Value"));
}

FText UEdGraphNode_PHPSetVar::GetNodeTitle(ENodeTitleType::Type TitleType) const
{
	return FText::FromString(FString::Printf(TEXT("Set $%s"), *VariableName));
}

FLinearColor UEdGraphNode_PHPSetVar::GetNodeTitleColor() const
{
	return FLinearColor(0.0f, 0.5f, 0.6f); // Bleu-vert élégant
}

FString UEdGraphNode_PHPSetVar::GeneratePHPCode(UEdGraphPin* FromPin)
{
	// On récupère ce qui est branché sur "Value"
	FString Val = GetConnectedPinValue(FName("Value"));

	// On génère : $maVariable = "Hello";
	return FString::Printf(TEXT("$%s = %s;\n"), *VariableName, *Val);
}

#if WITH_EDITOR
void UEdGraphNode_PHPSetVar::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);
	if (GetGraph()) GetGraph()->NotifyNodeChanged(this);
}
#endif