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
#include "EdGraphNode_PHPInclude.h"
#include "EdGraphNode_PHPCast.h"
#include "EdGraphNode_PHPMakeArray.h"
#include "EdGraphNode_PHPArrayGet.h"
#include "EdGraphNode_PHPFloat.h"
#include "EdGraphNode_PHPBool.h"
#include "EdGraphNode_PHPInt.h" 
#include "EdGraphNode_PHPSuperglobal.h"
#include "EdGraphNode_PHPForeach.h"
#include "EdGraphNode_PHPForeachAsso.h"
#include "EdGraphNode_PHPMakeArrayAsso.h"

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

	// --- INCLUDES ---
	TSharedPtr<FPHPGraphSchemaAction_NewNode> ActionInclude = TSharedPtr<FPHPGraphSchemaAction_NewNode>(new FPHPGraphSchemaAction_NewNode(
		FText::FromString("Flux PHP"), FText::FromString("Include / Require"), FText::FromString("Inclut un autre fichier PHP."), 0));
	ActionInclude->NodeTemplate = NewObject<UEdGraphNode_PHPInclude>(ContextMenuBuilder.OwnerOfTemporaries);
	ContextMenuBuilder.AddAction(ActionInclude);

	// --- CAST ET TYPES ---
	TSharedPtr<FPHPGraphSchemaAction_NewNode> ActionCast = TSharedPtr<FPHPGraphSchemaAction_NewNode>(new FPHPGraphSchemaAction_NewNode(
		FText::FromString(TEXT("Typage PHP")), FText::FromString(TEXT("Cast Type")), FText::FromString(TEXT("Force le type d'une variable.")), 0));
	ActionCast->NodeTemplate = NewObject<UEdGraphNode_PHPCast>(ContextMenuBuilder.OwnerOfTemporaries);
	ContextMenuBuilder.AddAction(ActionCast);

	// --- TABLEAUX ---
	TSharedPtr<FPHPGraphSchemaAction_NewNode> ActionMakeArray = TSharedPtr<FPHPGraphSchemaAction_NewNode>(new FPHPGraphSchemaAction_NewNode(
		FText::FromString(TEXT("Tableaux PHP")), FText::FromString(TEXT("Make Array")), FText::FromString(TEXT("Cree un tableau indexe.")), 0));
	ActionMakeArray->NodeTemplate = NewObject<UEdGraphNode_PHPMakeArray>(ContextMenuBuilder.OwnerOfTemporaries);
	ContextMenuBuilder.AddAction(ActionMakeArray);

	TSharedPtr<FPHPGraphSchemaAction_NewNode> ActionArrayGet = TSharedPtr<FPHPGraphSchemaAction_NewNode>(new FPHPGraphSchemaAction_NewNode(
		FText::FromString(TEXT("Tableaux PHP")), FText::FromString(TEXT("Array Get")), FText::FromString(TEXT("Récupère un élément du tableau via son index.")), 0));
	ActionArrayGet->NodeTemplate = NewObject<UEdGraphNode_PHPArrayGet>(ContextMenuBuilder.OwnerOfTemporaries);
	ContextMenuBuilder.AddAction(ActionArrayGet);

	// --- VARIABLES FLOAT ---
	TSharedPtr<FPHPGraphSchemaAction_NewNode> ActionFloat = TSharedPtr<FPHPGraphSchemaAction_NewNode>(new FPHPGraphSchemaAction_NewNode(
		FText::FromString(TEXT("Variables PHP")), FText::FromString(TEXT("Float")), FText::FromString(TEXT("Un nombre a virgule.")), 0));
	ActionFloat->NodeTemplate = NewObject<UEdGraphNode_PHPFloat>(ContextMenuBuilder.OwnerOfTemporaries);
	ContextMenuBuilder.AddAction(ActionFloat);

	// --- VARIABLES Bool ---
	TSharedPtr<FPHPGraphSchemaAction_NewNode> ActionBool = TSharedPtr<FPHPGraphSchemaAction_NewNode>(new FPHPGraphSchemaAction_NewNode(
		FText::FromString(TEXT("Variables PHP")), FText::FromString(TEXT("Bool")), FText::FromString(TEXT("Un boolean.")), 0));
	ActionBool->NodeTemplate = NewObject<UEdGraphNode_PHPBool>(ContextMenuBuilder.OwnerOfTemporaries);
	ContextMenuBuilder.AddAction(ActionBool);

	// --- VARIABLES INT ---
	TSharedPtr<FPHPGraphSchemaAction_NewNode> ActionInt = TSharedPtr<FPHPGraphSchemaAction_NewNode>(new FPHPGraphSchemaAction_NewNode(
		FText::FromString(TEXT("Variables PHP")), FText::FromString(TEXT("Int")), FText::FromString(TEXT("Un entier.")), 0));
	ActionInt->NodeTemplate = NewObject<UEdGraphNode_PHPInt>(ContextMenuBuilder.OwnerOfTemporaries);
	ContextMenuBuilder.AddAction(ActionInt);

	// --- WEB & API ---
	TSharedPtr<FPHPGraphSchemaAction_NewNode> ActionSuperglobal = TSharedPtr<FPHPGraphSchemaAction_NewNode>(new FPHPGraphSchemaAction_NewNode(
		FText::FromString(TEXT("API Web")), FText::FromString(TEXT("Superglobal ($_GET, $_POST...)")), FText::FromString(TEXT("Recupere des parametres HTTP.")), 0));
	ActionSuperglobal->NodeTemplate = NewObject<UEdGraphNode_PHPSuperglobal>(ContextMenuBuilder.OwnerOfTemporaries);
	ContextMenuBuilder.AddAction(ActionSuperglobal);

	// --- BOUCLES ---
	TSharedPtr<FPHPGraphSchemaAction_NewNode> ActionForeach = TSharedPtr<FPHPGraphSchemaAction_NewNode>(new FPHPGraphSchemaAction_NewNode(
		FText::FromString(TEXT("Flux PHP")), FText::FromString(TEXT("Foreach Loop (Array)")), FText::FromString(TEXT("Itere sur un tableau simple.")), 0));
	ActionForeach->NodeTemplate = NewObject<UEdGraphNode_PHPForeach>(ContextMenuBuilder.OwnerOfTemporaries);
	ContextMenuBuilder.AddAction(ActionForeach);

	TSharedPtr<FPHPGraphSchemaAction_NewNode> ActionForeachAsso = TSharedPtr<FPHPGraphSchemaAction_NewNode>(new FPHPGraphSchemaAction_NewNode(
		FText::FromString(TEXT("Flux PHP")), FText::FromString(TEXT("Foreach Loop (Associatif)")), FText::FromString(TEXT("Itere sur un tableau avec Cle/Valeur.")), 0));
	ActionForeachAsso->NodeTemplate = NewObject<UEdGraphNode_PHPForeachAsso>(ContextMenuBuilder.OwnerOfTemporaries);
	ContextMenuBuilder.AddAction(ActionForeachAsso);

	// --- Asso array ---
	TSharedPtr<FPHPGraphSchemaAction_NewNode> ActionMakeArrayAsso = TSharedPtr<FPHPGraphSchemaAction_NewNode>(new FPHPGraphSchemaAction_NewNode(
		FText::FromString(TEXT("Tableaux PHP")), FText::FromString(TEXT("Make Associative Array")), FText::FromString(TEXT("Cree un tableau Cle/Valeur.")), 0));
	ActionMakeArrayAsso->NodeTemplate = NewObject<UEdGraphNode_PHPMakeArrayAsso>(ContextMenuBuilder.OwnerOfTemporaries);
	ContextMenuBuilder.AddAction(ActionMakeArrayAsso);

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
	if ((A->PinType.PinCategory == FName("exec") && B->PinType.PinCategory != FName("exec")) ||
		(A->PinType.PinCategory != FName("exec") && B->PinType.PinCategory == FName("exec")))
	{
		return FPinConnectionResponse(CONNECT_RESPONSE_DISALLOW, TEXT("Impossible de connecter un flux d'exécution (Exec) à une donnée."));
	}
	// -------------------------------------------------------------

	// 3. On vérifie que les types correspondent (ou qu'un des deux est un Wildcard)
	if (A->PinType.PinCategory != B->PinType.PinCategory &&
		A->PinType.PinCategory != FName("wildcard") &&
		B->PinType.PinCategory != FName("wildcard"))
	{
		return FPinConnectionResponse(CONNECT_RESPONSE_DISALLOW, TEXT("Les types de données ne correspondent pas."));
	}

	return FPinConnectionResponse(CONNECT_RESPONSE_BREAK_OTHERS_AB, TEXT("Connexion valide."));
}

FLinearColor UEdGraphSchemaPHP::GetPinTypeColor(const FEdGraphPinType& PinType) const
{
	// On attribue les couleurs standards des Blueprints d'Unreal
	if (PinType.PinCategory == FName("exec")) return FLinearColor::White;
	if (PinType.PinCategory == FName("string")) return FLinearColor(1.0f, 0.0f, 1.0f); // Magenta
	if (PinType.PinCategory == FName("int")) return FLinearColor(0.1f, 0.6f, 0.4f); // Vert Cyan
	if (PinType.PinCategory == FName("float")) return FLinearColor(0.4f, 0.9f, 0.1f); // Vert Clair
	if (PinType.PinCategory == FName("bool")) return FLinearColor(0.6f, 0.0f, 0.0f); // Rouge
	if (PinType.PinCategory == FName("wildcard")) return FLinearColor(0.5f, 0.5f, 0.5f); // Gris

	return FLinearColor::Black; // Par défaut
}