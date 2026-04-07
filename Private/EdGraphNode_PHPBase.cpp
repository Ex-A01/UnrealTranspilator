#include "EdGraphNode_PHPBase.h"

FString UEdGraphNode_PHPBase::GeneratePHPCode(UEdGraphPin* FromPin)
{
	return TEXT(""); // Par défaut, un nœud ne génère rien
}

FString UEdGraphNode_PHPBase::GetConnectedPinValue(FName PinName)
{
	if (UEdGraphPin* Pin = FindPin(PinName, EGPD_Input))
	{
		if (Pin->LinkedTo.Num() > 0)
		{
			// NOUVEAU : On récupère le Pin spécifique auquel on est connecté !
			UEdGraphPin* LinkedPin = Pin->LinkedTo[0];

			if (UEdGraphNode_PHPBase* LinkedNode = Cast<UEdGraphNode_PHPBase>(LinkedPin->GetOwningNode()))
			{
				// On demande à ce nœud de générer son code POUR CE PIN PRÉCIS
				return LinkedNode->GeneratePHPCode(LinkedPin);
			}
		}
	}
	return TEXT("null");
}