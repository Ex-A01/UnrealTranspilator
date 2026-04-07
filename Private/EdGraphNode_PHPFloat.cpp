#include "EdGraphNode_PHPFloat.h"

void UEdGraphNode_PHPFloat::AllocateDefaultPins()
{
	// On crée un pin de sortie de type "Float"
	CreatePin(EGPD_Output, FName("Float"), FName("Value"));
}

FText UEdGraphNode_PHPFloat::GetNodeTitle(ENodeTitleType::Type TitleType) const
{
	// SanitizeFloat nettoie l'affichage (enlève les 0 inutiles)
	FString FloatString = FString::SanitizeFloat(FloatValue);
	return FText::FromString(FString::Printf(TEXT("Float: %s"), *FloatString));
}

FLinearColor UEdGraphNode_PHPFloat::GetNodeTitleColor() const
{
	// Le fameux vert clair classique des floats dans Unreal
	return FLinearColor(0.2f, 0.8f, 0.2f);
}

FString UEdGraphNode_PHPFloat::GeneratePHPCode(UEdGraphPin* FromPin)
{
	// On retourne simplement la valeur propre pour le PHP
	return FString::SanitizeFloat(FloatValue);
}

#if WITH_EDITOR
void UEdGraphNode_PHPFloat::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);

	// On rafraîchit l'affichage du nœud quand la valeur change dans le panneau de droite
	if (GetGraph())
	{
		GetGraph()->NotifyNodeChanged(this);
	}
}
#endif