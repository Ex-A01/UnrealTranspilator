#include "EdGraphNode_PHPMaths.h"

void UEdGraphNode_PHPMaths::AllocateDefaultPins()
{
	// Nœud de données pur (pas de flux d'exécution Exec)
	CreatePin(EGPD_Input, FName("wildcard"), FName("A"));
	CreatePin(EGPD_Input, FName("wildcard"), FName("B"));
	CreatePin(EGPD_Output, FName("wildcard"), FName("Result"));
}

FText UEdGraphNode_PHPMaths::GetNodeTitle(ENodeTitleType::Type TitleType) const
{
	// On change le titre du nœud dynamiquement en fonction de l'opération sélectionnée
	switch (Operation)
	{
	case EPHPMathOperation::Add:		return FText::FromString("PHP Maths : Add (+)");
	case EPHPMathOperation::Subtract:	return FText::FromString("PHP Maths : Subtract (-)");
	case EPHPMathOperation::Multiply:	return FText::FromString("PHP Maths : Multiply (*)");
	case EPHPMathOperation::Divide:		return FText::FromString("PHP Maths : Divide (/)");
	case EPHPMathOperation::Modulo:		return FText::FromString("PHP Maths : Modulo (%)");
	default:							return FText::FromString("PHP Maths");
	}
}

FLinearColor UEdGraphNode_PHPMaths::GetNodeTitleColor() const
{
	return FLinearColor(0.2f, 0.6f, 0.2f); // Vert sapin pour les maths
}

FString UEdGraphNode_PHPMaths::GeneratePHPCode(UEdGraphPin* FromPin)
{
	// 1. On récupère les valeurs branchées (récursion gérée par GetConnectedPinValue)
	FString ValA = GetConnectedPinValue(FName("A"));
	FString ValB = GetConnectedPinValue(FName("B"));

	// Si un pin n'est pas branché, on évite de casser le code PHP en mettant 0 par défaut
	if (ValA == "null" || ValA.IsEmpty()) ValA = "0";
	if (ValB == "null" || ValB.IsEmpty()) ValB = "0";

	// 2. On détermine le symbole mathématique
	FString OperatorSymbol = "";
	switch (Operation)
	{
	case EPHPMathOperation::Add:		OperatorSymbol = "+"; break;
	case EPHPMathOperation::Subtract:	OperatorSymbol = "-"; break;
	case EPHPMathOperation::Multiply:	OperatorSymbol = "*"; break;
	case EPHPMathOperation::Divide:		OperatorSymbol = "/"; break;
	case EPHPMathOperation::Modulo:		OperatorSymbol = "%"; break;
	}

	// 3. On retourne l'expression complète encapsulée dans des parenthèses
	// Ex: (5 + $maVar)
	return FString::Printf(TEXT("(%s %s %s)"), *ValA, *OperatorSymbol, *ValB);
}

#if WITH_EDITOR
void UEdGraphNode_PHPMaths::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);

	// Si l'utilisateur modifie la propriété "Operation" dans le panneau de détails, on actualise l'affichage du nœud
	FName PropertyName = (PropertyChangedEvent.Property != nullptr) ? PropertyChangedEvent.Property->GetFName() : NAME_None;
	if (PropertyName == GET_MEMBER_NAME_CHECKED(UEdGraphNode_PHPMaths, Operation))
	{
		if (GetGraph())
		{
			GetGraph()->NotifyNodeChanged(this);
		}
	}
}
#endif