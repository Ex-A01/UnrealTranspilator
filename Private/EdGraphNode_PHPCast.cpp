#include "EdGraphNode_PHPCast.h"

void UEdGraphNode_PHPCast::AllocateDefaultPins()
{
	// Entrée : on accepte n'importe quoi
	CreatePin(EGPD_Input, FName("wildcard"), FName("Value"));

	// Sortie : le nom de la catégorie correspondra à notre type (utile pour la couleur)
	FName OutputCategory = FName("wildcard");
	switch (TargetType)
	{
	case EPHPType::Int:		OutputCategory = FName("Int"); break;
	case EPHPType::Float:	OutputCategory = FName("Float"); break;
	case EPHPType::String:	OutputCategory = FName("String"); break;
	case EPHPType::Boolean:	OutputCategory = FName("Boolean"); break;
	case EPHPType::Array:	OutputCategory = FName("Array"); break;
	}
	CreatePin(EGPD_Output, OutputCategory, FName("Result"));
}

FText UEdGraphNode_PHPCast::GetNodeTitle(ENodeTitleType::Type TitleType) const
{
	FString TypeStr;
	switch (TargetType)
	{
	case EPHPType::Int:		TypeStr = "(int)"; break;
	case EPHPType::Float:	TypeStr = "(float)"; break;
	case EPHPType::String:	TypeStr = "(string)"; break;
	case EPHPType::Boolean:	TypeStr = "(bool)"; break;
	case EPHPType::Array:	TypeStr = "(array)"; break;
	}
	return FText::FromString(FString::Printf(TEXT("Cast %s"), *TypeStr));
}

FLinearColor UEdGraphNode_PHPCast::GetNodeTitleColor() const
{
	return FLinearColor(0.4f, 0.4f, 0.4f); // Gris neutre pour la conversion
}

FString UEdGraphNode_PHPCast::GeneratePHPCode(UEdGraphPin* FromPin)
{
	FString Val = GetConnectedPinValue(FName("Value"));
	if (Val == "null" || Val.IsEmpty()) Val = "null";

	FString TypeStr;
	switch (TargetType)
	{
	case EPHPType::Int:		TypeStr = "int"; break;
	case EPHPType::Float:	TypeStr = "float"; break;
	case EPHPType::String:	TypeStr = "string"; break;
	case EPHPType::Boolean:	TypeStr = "bool"; break;
	case EPHPType::Array:	TypeStr = "array"; break;
	}

	// Génère : (int)$maVar
	return FString::Printf(TEXT("(%s)%s"), *TypeStr, *Val);
}

#if WITH_EDITOR
void UEdGraphNode_PHPCast::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);

	FName PropertyName = (PropertyChangedEvent.Property != nullptr) ? PropertyChangedEvent.Property->GetFName() : NAME_None;
	if (PropertyName == GET_MEMBER_NAME_CHECKED(UEdGraphNode_PHPCast, TargetType))
	{
		// Si on change le type, on doit recréer les pins pour mettre à jour la catégorie (et donc la couleur)
		Pins.Empty();
		AllocateDefaultPins();
		if (GetGraph()) GetGraph()->NotifyNodeChanged(this);
	}
}
#endif