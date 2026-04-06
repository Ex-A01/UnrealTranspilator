#include "EdGraphSchemaPHP.h"
#include "EdGraphNode_PHPEcho.h"
#include "EdGraph/EdGraph.h"
#include "EdGraphNode_PHPBegin.h"
#include "EdGraphNode_PHPEnd.h"
#include "EdGraphNode_PHPString.h"
#include "EdGraphNode_PHPGetVar.h"
#include "EdGraphNode_PHPSetVar.h"

UEdGraphNode* FPHPGraphSchemaAction_NewNode::PerformAction(class UEdGraph* ParentGraph, UEdGraphPin* FromPin, const FVector2D Location, bool bSelectNewNode)
{
	// On crée le nœud physiquement dans le graphe
	UEdGraphNode* ResultNode = nullptr;

	if (NodeTemplate != nullptr)
	{
		const FScopedTransaction Transaction(FText::FromString("Add PHP Node"));
		ParentGraph->Modify();

		// On duplique notre template pour l'ajouter au graphe
		ResultNode = DuplicateObject<UEdGraphNode>(NodeTemplate, ParentGraph);
		ResultNode->SetFlags(RF_Transactional);
		ParentGraph->AddNode(ResultNode, true, bSelectNewNode);

		ResultNode->CreateNewGuid();
		ResultNode->PostPlacedNewNode();
		ResultNode->AllocateDefaultPins(); // On génère les pins
		ResultNode->NodePosX = Location.X;
		ResultNode->NodePosY = Location.Y;
		ResultNode->SnapToGrid(16); // On aligne sur la grille
	}

	return ResultNode;
}

void UEdGraphSchemaPHP::GetGraphContextActions(FGraphContextMenuBuilder& ContextMenuBuilder) const
{
	// --- NŒUDS DE FLUX (Begin / End) ---
	TSharedPtr<FPHPGraphSchemaAction_NewNode> ActionBegin = TSharedPtr<FPHPGraphSchemaAction_NewNode>(new FPHPGraphSchemaAction_NewNode(
		FText::FromString("Flux PHP"), FText::FromString("Begin"), FText::FromString("Point d'entrée du script."), 0));
	ActionBegin->NodeTemplate = NewObject<UEdGraphNode_PHPBegin>(ContextMenuBuilder.OwnerOfTemporaries);
	ContextMenuBuilder.AddAction(ActionBegin);

	TSharedPtr<FPHPGraphSchemaAction_NewNode> ActionEnd = TSharedPtr<FPHPGraphSchemaAction_NewNode>(new FPHPGraphSchemaAction_NewNode(
		FText::FromString("Flux PHP"), FText::FromString("End"), FText::FromString("Point de sortie du script."), 0));
	ActionEnd->NodeTemplate = NewObject<UEdGraphNode_PHPEnd>(ContextMenuBuilder.OwnerOfTemporaries);
	ContextMenuBuilder.AddAction(ActionEnd);

	// --- NŒUDS DE DONNÉES (String) ---
	TSharedPtr<FPHPGraphSchemaAction_NewNode> ActionString = TSharedPtr<FPHPGraphSchemaAction_NewNode>(new FPHPGraphSchemaAction_NewNode(
		FText::FromString("Variables PHP"), FText::FromString("String"), FText::FromString("Une chaîne de caractères statique."), 0));
	ActionString->NodeTemplate = NewObject<UEdGraphNode_PHPString>(ContextMenuBuilder.OwnerOfTemporaries);
	ContextMenuBuilder.AddAction(ActionString);

	// --- NŒUDS DE FONCTIONS (Echo) ---
	TSharedPtr<FPHPGraphSchemaAction_NewNode> ActionEcho = TSharedPtr<FPHPGraphSchemaAction_NewNode>(new FPHPGraphSchemaAction_NewNode(
		FText::FromString("Fonctions PHP"), FText::FromString("Echo"), FText::FromString("Affiche une chaîne de caractères (echo)."), 0));
	ActionEcho->NodeTemplate = NewObject<UEdGraphNode_PHPEcho>(ContextMenuBuilder.OwnerOfTemporaries);
	ContextMenuBuilder.AddAction(ActionEcho);

	// --- VARIABLES ---
	TSharedPtr<FPHPGraphSchemaAction_NewNode> ActionSetVar = TSharedPtr<FPHPGraphSchemaAction_NewNode>(new FPHPGraphSchemaAction_NewNode(
		FText::FromString("Variables PHP"), FText::FromString("Set Variable"), FText::FromString("Assigne une valeur à une variable."), 0));
	ActionSetVar->NodeTemplate = NewObject<UEdGraphNode_PHPSetVar>(ContextMenuBuilder.OwnerOfTemporaries);
	ContextMenuBuilder.AddAction(ActionSetVar);

	TSharedPtr<FPHPGraphSchemaAction_NewNode> ActionGetVar = TSharedPtr<FPHPGraphSchemaAction_NewNode>(new FPHPGraphSchemaAction_NewNode(
		FText::FromString("Variables PHP"), FText::FromString("Get Variable"), FText::FromString("Lit la valeur d'une variable."), 0));
	ActionGetVar->NodeTemplate = NewObject<UEdGraphNode_PHPGetVar>(ContextMenuBuilder.OwnerOfTemporaries);
	ContextMenuBuilder.AddAction(ActionGetVar);
}

const FPinConnectionResponse UEdGraphSchemaPHP::CanCreateConnection(const UEdGraphPin* A, const UEdGraphPin* B) const
{
	// 1. On empêche de connecter un nœud à lui-même
	if (A->GetOwningNode() == B->GetOwningNode())
	{
		return FPinConnectionResponse(CONNECT_RESPONSE_DISALLOW, TEXT("Impossible de connecter un nœud à lui-même."));
	}

	// 2. On empêche de relier deux entrées ou deux sorties ensemble
	if (A->Direction == B->Direction)
	{
		return FPinConnectionResponse(CONNECT_RESPONSE_DISALLOW, TEXT("Impossible de connecter deux pins de même direction."));
	}

	// 3. On vérifie que les types correspondent (ou qu'un des deux est un Wildcard)
	if (A->PinType.PinCategory != B->PinType.PinCategory &&
		A->PinType.PinCategory != FName("Wildcard") &&
		B->PinType.PinCategory != FName("Wildcard"))
	{
		return FPinConnectionResponse(CONNECT_RESPONSE_DISALLOW, TEXT("Les types de données ne correspondent pas."));
	}

	// 4. Si tout est bon, on autorise la connexion !
	// CONNECT_RESPONSE_BREAK_OTHERS_AB permet de débrancher l'ancien fil si le pin ne supporte qu'une seule connexion
	return FPinConnectionResponse(CONNECT_RESPONSE_BREAK_OTHERS_AB, TEXT("Connexion valide."));
}