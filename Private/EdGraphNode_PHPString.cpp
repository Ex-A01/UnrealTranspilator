#include "EdGraphNode_PHPString.h"

void UEdGraphNode_PHPString::AllocateDefaultPins()
{
	// Un pin de sortie de type "String" (et non "Exec")
	CreatePin(EGPD_Output, FName("String"), FName("Value"));
}

FText UEdGraphNode_PHPString::GetNodeTitle(ENodeTitleType::Type TitleType) const
{
	// Le titre du nœud affichera dynamiquement la valeur du texte !
	return FText::FromString(FString::Printf(TEXT("String: '%s'"), *TextValue));
}

FLinearColor UEdGraphNode_PHPString::GetNodeTitleColor() const
{
	return FLinearColor(0.6f, 0.2f, 0.8f); // Violet pour les variables de type String
}

#if WITH_EDITOR
void UEdGraphNode_PHPString::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);

	// On vérifie que c'est bien TextValue qui a changé (bonne pratique)
	FName PropertyName = (PropertyChangedEvent.Property != nullptr) ? PropertyChangedEvent.Property->GetFName() : NAME_None;
	if (PropertyName == GET_MEMBER_NAME_CHECKED(UEdGraphNode_PHPString, TextValue))
	{
		// On notifie le graphe que ce nœud doit être redessiné
		if (GetGraph())
		{
			GetGraph()->NotifyNodeChanged(this);
		}
	}
}

FString UEdGraphNode_PHPString::GeneratePHPCode(UEdGraphPin* FromPin)
{
	// Un nœud String génère simplement sa valeur entourée de guillemets simples
	return FString::Printf(TEXT("'%s'"), *TextValue);
}
#endif