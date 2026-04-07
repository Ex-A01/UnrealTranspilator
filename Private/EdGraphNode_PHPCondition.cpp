#include "EdGraphNode_PHPCondition.h"

void UEdGraphNode_PHPCondition::AllocateDefaultPins()
{
	// Nœud de données (Pas de Exec)
	CreatePin(EGPD_Input, FName("wildcard"), FName("A"));
	CreatePin(EGPD_Input, FName("wildcard"), FName("B"));

	// La sortie représentera la condition évaluée
	CreatePin(EGPD_Output, FName("Boolean"), FName("Result"));
}

FText UEdGraphNode_PHPCondition::GetNodeTitle(ENodeTitleType::Type TitleType) const
{
	switch (Operator)
	{
	case EPHPConditionOperator::Equal:			return FText::FromString("PHP : Equal (==)");
	case EPHPConditionOperator::NotEqual:		return FText::FromString("PHP : Not Equal (!=)");
	case EPHPConditionOperator::Greater:		return FText::FromString("PHP : Greater (>)");
	case EPHPConditionOperator::GreaterOrEqual:	return FText::FromString("PHP : Greater or Equal (>=)");
	case EPHPConditionOperator::Less:			return FText::FromString("PHP : Less (<)");
	case EPHPConditionOperator::LessOrEqual:	return FText::FromString("PHP : Less or Equal (<=)");
	default:									return FText::FromString("PHP Condition");
	}
}

FLinearColor UEdGraphNode_PHPCondition::GetNodeTitleColor() const
{
	return FLinearColor(0.8f, 0.1f, 0.1f); // Un rouge/bordeaux pour les conditions
}

FString UEdGraphNode_PHPCondition::GeneratePHPCode(UEdGraphPin* FromPin)
{
	FString ValA = GetConnectedPinValue(FName("A"));
	FString ValB = GetConnectedPinValue(FName("B"));

	if (ValA == "null" || ValA.IsEmpty()) ValA = "false";
	if (ValB == "null" || ValB.IsEmpty()) ValB = "false";

	FString OperatorSymbol = "";
	switch (Operator)
	{
	case EPHPConditionOperator::Equal:			OperatorSymbol = "=="; break;
	case EPHPConditionOperator::NotEqual:		OperatorSymbol = "!="; break;
	case EPHPConditionOperator::Greater:		OperatorSymbol = ">"; break;
	case EPHPConditionOperator::GreaterOrEqual:	OperatorSymbol = ">="; break;
	case EPHPConditionOperator::Less:			OperatorSymbol = "<"; break;
	case EPHPConditionOperator::LessOrEqual:	OperatorSymbol = "<="; break;
	}

	// Renvoie l'expression conditionnelle prête à être injectée dans un If !
	return FString::Printf(TEXT("%s %s %s"), *ValA, *OperatorSymbol, *ValB);
}

#if WITH_EDITOR
void UEdGraphNode_PHPCondition::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);
	FName PropertyName = (PropertyChangedEvent.Property != nullptr) ? PropertyChangedEvent.Property->GetFName() : NAME_None;
	if (PropertyName == GET_MEMBER_NAME_CHECKED(UEdGraphNode_PHPCondition, Operator))
	{
		if (GetGraph()) GetGraph()->NotifyNodeChanged(this);
	}
}
#endif