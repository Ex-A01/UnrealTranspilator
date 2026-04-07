#include "EdGraphSchemaPHP.h"
#include "EdGraphNode_PHPEcho.h"
#include "EdGraph/EdGraph.h"
#include "EdGraphNode_PHPBegin.h"
#include "EdGraphNode_PHPEnd.h"
#include "EdGraphNode_PHPString.h"
#include "EdGraphNode_PHPGetVar.h"
#include "EdGraphNode_PHPSetVar.h"
#include "EdGraphNode_PHPMaths.h"
#include "EdGraphNode_PHPBranch.h"
#include "EdGraphNode_PHPCondition.h"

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

	TSharedPtr<FPHPGraphSchemaAction_NewNode> ActionBranch = TSharedPtr<FPHPGraphSchemaAction_NewNode>(new FPHPGraphSchemaAction_NewNode(
		FText::FromString("Flux PHP"), FText::FromString("Branch (If)"), FText::FromString("Condition If/Else."), 0));
	ActionBranch->NodeTemplate = NewObject<UEdGraphNode_PHPBranch>(ContextMenuBuilder.OwnerOfTemporaries);
	ContextMenuBuilder.AddAction(ActionBranch);

	TSharedPtr<FPHPGraphSchemaAction_NewNode> ActionMaths = TSharedPtr<FPHPGraphSchemaAction_NewNode>(new FPHPGraphSchemaAction_NewNode(
		FText::FromString("Opérations PHP"), FText::FromString("Maths (+, -, *, /)"), FText::FromString("Effectue une opération mathématique entre deux valeurs."), 0));
	ActionMaths->NodeTemplate = NewObject<UEdGraphNode_PHPMaths>(ContextMenuBuilder.OwnerOfTemporaries);
	ContextMenuBuilder.AddAction(ActionMaths);

	TSharedPtr<FPHPGraphSchemaAction_NewNode> ActionCondition = TSharedPtr<FPHPGraphSchemaAction_NewNode>(new FPHPGraphSchemaAction_NewNode(
		FText::FromString("Logique PHP"), FText::FromString("Condition (==, <, >)"), FText::FromString("Compare deux valeurs."), 0));
	ActionCondition->NodeTemplate = NewObject<UEdGraphNode_PHPCondition>(ContextMenuBuilder.OwnerOfTemporaries);
	ContextMenuBuilder.AddAction(ActionCondition);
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

	// --- NOUVELLE SÉCURITÉ : Empêcher de mélanger Exec et Data ---
	if ((A->PinType.PinCategory == FName("Exec") && B->PinType.PinCategory != FName("Exec")) ||
		(A->PinType.PinCategory != FName("Exec") && B->PinType.PinCategory == FName("Exec")))
	{
		return FPinConnectionResponse(CONNECT_RESPONSE_DISALLOW, TEXT("Impossible de connecter un flux d'exécution (Exec) à une donnée."));
	}
	// -------------------------------------------------------------

	// 3. On vérifie que les types correspondent (ou qu'un des deux est un Wildcard)
	if (A->PinType.PinCategory != B->PinType.PinCategory &&
		A->PinType.PinCategory != FName("Wildcard") &&
		B->PinType.PinCategory != FName("Wildcard"))
	{
		return FPinConnectionResponse(CONNECT_RESPONSE_DISALLOW, TEXT("Les types de données ne correspondent pas."));
	}

	return FPinConnectionResponse(CONNECT_RESPONSE_BREAK_OTHERS_AB, TEXT("Connexion valide."));
}