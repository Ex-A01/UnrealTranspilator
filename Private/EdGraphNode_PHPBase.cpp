#include "EdGraphNode_PHPBase.h"

FString UEdGraphNode_PHPBase::GeneratePHPCode()
{
	return TEXT(""); // Par défaut, un nœud ne génère rien
}

FString UEdGraphNode_PHPBase::GetConnectedPinValue(FName PinName)
{
	// On cherche le Pin demandé
	if (UEdGraphPin* Pin = FindPin(PinName, EGPD_Input))
	{
		// S'il y a un fil branché dessus...
		if (Pin->LinkedTo.Num() > 0)
		{
			// On récupère le nœud à l'autre bout du fil
			if (UEdGraphNode_PHPBase* LinkedNode = Cast<UEdGraphNode_PHPBase>(Pin->LinkedTo[0]->GetOwningNode()))
			{
				// RÉCURSION : On demande à ce nœud de générer son propre code !
				return LinkedNode->GeneratePHPCode();
			}
		}
	}

	// S'il n'y a rien de branché, on retourne un null ou une chaîne vide côté PHP
	return TEXT("null");
}