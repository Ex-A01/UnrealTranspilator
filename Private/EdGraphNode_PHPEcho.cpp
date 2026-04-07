#include "EdGraphNode_PHPEcho.h"

void UEdGraphNode_PHPEcho::AllocateDefaultPins()
{
	// 1. Un Pin d'entrée pour l'exécution (le flux du programme)
	CreatePin(EGPD_Input, FName("exec"), FName("In"));

	// 2. Un Pin de sortie pour continuer l'exécution
	CreatePin(EGPD_Output, FName("exec"), FName("Out"));

	// 3. Un Pin d'entrée pour la donnée à afficher (ex: une chaîne de caractères)
	CreatePin(EGPD_Input, FName("String"), FName("TextToEcho"));
}

FText UEdGraphNode_PHPEcho::GetNodeTitle(ENodeTitleType::Type TitleType) const
{
	return FText::FromString("PHP : Echo");
}

FLinearColor UEdGraphNode_PHPEcho::GetNodeTitleColor() const
{
	// Un petit vert d'eau pour les fonctions d'affichage
	return FLinearColor(0.2f, 0.8f, 0.4f);
}

FString UEdGraphNode_PHPEcho::GeneratePHPCode(UEdGraphPin* FromPin)
{
	// Le Echo demande ce qui est branché sur "TextToEcho", et génère la ligne complète
	FString ValueToEcho = GetConnectedPinValue(FName("TextToEcho"));
	return FString::Printf(TEXT("echo %s;\n"), *ValueToEcho);
}