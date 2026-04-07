#include "EdGraphNode_PHPMakeArrayAsso.h"

void UEdGraphNode_PHPMakeArrayAsso::AllocateDefaultPins()
{
	// Le tableau final en sortie, avec l'icône de Dictionnaire (Map)
	UEdGraphPin* OutArrayPin = CreatePin(EGPD_Output, FName("wildcard"), FName("Array"));
	OutArrayPin->PinType.ContainerType = EPinContainerType::Map;

	// On crée les paires de Pins (Clé et Valeur)
	for (int32 i = 0; i < NumElements; ++i)
	{
		// Pin pour la Clé (doit souvent être un String ou un Int en PHP)
		CreatePin(EGPD_Input, FName("string"), FName(*FString::Printf(TEXT("Key %d"), i)));

		// Pin pour la Valeur (n'importe quoi)
		CreatePin(EGPD_Input, FName("wildcard"), FName(*FString::Printf(TEXT("Value %d"), i)));
	}
}

FText UEdGraphNode_PHPMakeArrayAsso::GetNodeTitle(ENodeTitleType::Type TitleType) const
{
	return FText::FromString("Make Associative Array");
}

FLinearColor UEdGraphNode_PHPMakeArrayAsso::GetNodeTitleColor() const
{
	return FLinearColor(0.7f, 0.1f, 0.4f); // Un magenta un peu plus sombre que l'Array classique
}

FString UEdGraphNode_PHPMakeArrayAsso::GeneratePHPCode(UEdGraphPin* FromPin)
{
	FString ArrayElements = "";

	for (int32 i = 0; i < NumElements; ++i)
	{
		FString KeyVal = GetConnectedPinValue(FName(*FString::Printf(TEXT("Key %d"), i)));
		FString ValVal = GetConnectedPinValue(FName(*FString::Printf(TEXT("Value %d"), i)));

		// Valeurs par défaut si rien n'est branché
		if (KeyVal == "null" || KeyVal.IsEmpty()) KeyVal = "''";
		if (ValVal == "null" || ValVal.IsEmpty()) ValVal = "null";

		// Génère : 'cle' => $valeur
		ArrayElements += FString::Printf(TEXT("%s => %s"), *KeyVal, *ValVal);

		if (i < NumElements - 1)
		{
			ArrayElements += ", ";
		}
	}

	// Génère le tableau global : ['cle1' => $val1, 'cle2' => $val2]
	return FString::Printf(TEXT("[%s]"), *ArrayElements);
}

#if WITH_EDITOR
void UEdGraphNode_PHPMakeArrayAsso::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);

	FName PropertyName = (PropertyChangedEvent.Property != nullptr) ? PropertyChangedEvent.Property->GetFName() : NAME_None;
	if (PropertyName == GET_MEMBER_NAME_CHECKED(UEdGraphNode_PHPMakeArrayAsso, NumElements))
	{
		if (NumElements < 0) NumElements = 0;

		Pins.Empty();
		AllocateDefaultPins();
		if (GetGraph()) GetGraph()->NotifyNodeChanged(this);
	}
}
#endif