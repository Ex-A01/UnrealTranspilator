#include "EdGraphNode_PHPMakeArray.h"

void UEdGraphNode_PHPMakeArray::AllocateDefaultPins()
{
	// 1. On attrape le pin de sortie
	UEdGraphPin* OutArrayPin = CreatePin(EGPD_Output, FName("wildcard"), FName("Array"));

	// 2. On lui donne le style visuel d'un Array (la fameuse grille 3x3)
	OutArrayPin->PinType.ContainerType = EPinContainerType::Array;

	for (int32 i = 0; i < NumElements; ++i)
	{
		CreatePin(EGPD_Input, FName("wildcard"), FName(*FString::Printf(TEXT("[%d]"), i)));
	}
}

FText UEdGraphNode_PHPMakeArray::GetNodeTitle(ENodeTitleType::Type TitleType) const
{
	return FText::FromString("Make Array");
}

FLinearColor UEdGraphNode_PHPMakeArray::GetNodeTitleColor() const
{
	return FLinearColor(0.8f, 0.2f, 0.5f); // Rose/Magenta pour les tableaux
}

FString UEdGraphNode_PHPMakeArray::GeneratePHPCode(UEdGraphPin* FromPin)
{
	FString ArrayElements = "";

	for (int32 i = 0; i < NumElements; ++i)
	{
		FName PinName = FName(*FString::Printf(TEXT("[%d]"), i));
		FString Val = GetConnectedPinValue(PinName);

		if (Val == "null" || Val.IsEmpty()) Val = "null";

		ArrayElements += Val;

		// Ajoute une virgule s'il reste des éléments après celui-ci
		if (i < NumElements - 1)
		{
			ArrayElements += ", ";
		}
	}

	// Génère la syntaxe moderne des tableaux : [$val1, $val2, null]
	return FString::Printf(TEXT("[%s]"), *ArrayElements);
}

#if WITH_EDITOR
void UEdGraphNode_PHPMakeArray::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);

	FName PropertyName = (PropertyChangedEvent.Property != nullptr) ? PropertyChangedEvent.Property->GetFName() : NAME_None;
	if (PropertyName == GET_MEMBER_NAME_CHECKED(UEdGraphNode_PHPMakeArray, NumElements))
	{
		// Sécurité : pas de tableau à taille négative
		if (NumElements < 0) NumElements = 0;

		// On détruit les anciens pins et on les reconstruit
		Pins.Empty();
		AllocateDefaultPins();
		if (GetGraph()) GetGraph()->NotifyNodeChanged(this);
	}
}
#endif