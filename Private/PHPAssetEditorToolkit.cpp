#include "PHPAssetEditorToolkit.h"
#include "PHPGraphAsset.h"
#include "EdGraphPHP.h"
#include "EdGraphSchemaPHP.h"
#include "GraphEditor.h"
#include "Widgets/Docking/SDockTab.h"
#include "PropertyEditorModule.h"
#include "Modules/ModuleManager.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Framework/MultiBox/MultiBoxBuilder.h"
#include "Framework/Commands/GenericCommands.h" // Pour la commande "Delete" standard
#include "ScopedTransaction.h" // Pour supporter le Ctrl+Z (Undo)
#include "HAL/PlatformApplicationMisc.h" // Pour le Presse-papiers OS (Clipboard)
#include "EdGraphUtilities.h"            // Pour convertir les noeuds en texte et inversement
// (Assure-toi d'inclure les nœuds qu'on va lire !)
#include "EdGraphNode_PHPBegin.h"
#include "EdGraphNode_PHPEnd.h"
#include "EdGraphNode_PHPEcho.h"
#include "EdGraphNode_PHPString.h"
#include "EdGraphNode_PHPForeach.h"
#include "EdGraphNode_PHPForeachAsso.h"


#define LOCTEXT_NAMESPACE "PHPAssetEditor"
const FName PHPGraphTabId(TEXT("PHPAssetEditor_Graph"));

// Ajoute cet identifiant en haut avec l'autre (sous PHPGraphTabId)
const FName PHPDetailsTabId(TEXT("PHPAssetEditor_Details"));

void FPHPAssetEditorToolkit::Initialize(const EToolkitMode::Type Mode, const TSharedPtr<class IToolkitHost>& InitToolkitHost, UPHPGraphAsset* InAsset)
{
	PHPAsset = InAsset;

	if (!PHPAsset->Graph)
	{
		PHPAsset->Graph = NewObject<UEdGraphPHP>(PHPAsset, UEdGraphPHP::StaticClass(), NAME_None, RF_Transactional);
		PHPAsset->Graph->Schema = UEdGraphSchemaPHP::StaticClass();
	}

	// --- NOUVEAU : Création du Panneau de Propriétés ---
	FPropertyEditorModule& PropertyEditorModule = FModuleManager::GetModuleChecked<FPropertyEditorModule>("PropertyEditor");
	FDetailsViewArgs DetailsViewArgs;
	DetailsViewArgs.NameAreaSettings = FDetailsViewArgs::HideNameArea;
	DetailsView = PropertyEditorModule.CreateDetailView(DetailsViewArgs);
	DetailsView->SetObject(PHPAsset); // Par défaut, on affiche les propriétés de l'Asset


	// --- NOUVEAU : On crée la liste des commandes AVANT de créer le widget ---
	CreateCommandList();

	FGraphAppearanceInfo AppearanceInfo;
	AppearanceInfo.CornerText = FText::FromString("PHP Transpiler Graph");

	SGraphEditor::FGraphEditorEvents GraphEvents;
	GraphEvents.OnSelectionChanged = SGraphEditor::FOnSelectionChanged::CreateSP(this, &FPHPAssetEditorToolkit::OnNodeSelectionChanged);

	// On crée le widget en lui passant nos commandes
	GraphEditorWidget = SNew(SGraphEditor)
		.IsEditable(true)
		.Appearance(AppearanceInfo)
		.GraphToEdit(PHPAsset->Graph)
		.GraphEvents(GraphEvents)
		.AdditionalCommands(GraphEditorCommands); // <-- ON INJECTE LES COMMANDES ICI !

	// 3. NOUVEAU LAYOUT (Graphe à gauche (80%), Détails à droite (20%))
	const TSharedRef<FTabManager::FLayout> StandaloneDefaultLayout = FTabManager::NewLayout("Standalone_PHPAssetEditor_Layout_v2")
		->AddArea
		(
			FTabManager::NewPrimaryArea()
			->SetOrientation(Orient_Horizontal) // Division Horizontale
			->Split
			(
				FTabManager::NewStack()
				->SetSizeCoefficient(0.8f) // 80% de la largeur
				->AddTab(PHPGraphTabId, ETabState::OpenedTab)
			)
			->Split
			(
				FTabManager::NewStack()
				->SetSizeCoefficient(0.2f) // 20% de la largeur
				->AddTab(PHPDetailsTabId, ETabState::OpenedTab) // Onglet des détails
			)
		);

	// --- NOUVEAU : Ajout du bouton dans la barre d'outils ---
	TSharedPtr<FExtender> ToolbarExtender = MakeShareable(new FExtender);
	ToolbarExtender->AddToolBarExtension(
		"Asset", // On s'accroche à la section "Asset" par défaut
		EExtensionHook::After,
		GetToolkitCommands(),
		FToolBarExtensionDelegate::CreateRaw(this, &FPHPAssetEditorToolkit::FillToolbar)
	);
	AddToolbarExtender(ToolbarExtender);

	InitAssetEditor(Mode, InitToolkitHost, FName("PHPAssetEditorApp"), StandaloneDefaultLayout, true, true, PHPAsset);
}

void FPHPAssetEditorToolkit::RegisterTabSpawners(const TSharedRef<class FTabManager>& InTabManager)
{
	WorkspaceMenuCategory = InTabManager->AddLocalWorkspaceMenuCategory(LOCTEXT("WorkspaceMenu_PHPEditor", "PHP Editor"));
	FAssetEditorToolkit::RegisterTabSpawners(InTabManager);

	InTabManager->RegisterTabSpawner(PHPGraphTabId, FOnSpawnTab::CreateSP(this, &FPHPAssetEditorToolkit::SpawnTab_Graph))
		.SetDisplayName(LOCTEXT("GraphTab", "Graph PHP"))
		.SetGroup(WorkspaceMenuCategory.ToSharedRef());

	// --- NOUVEAU : Enregistrer l'onglet des détails ---
	InTabManager->RegisterTabSpawner(PHPDetailsTabId, FOnSpawnTab::CreateSP(this, &FPHPAssetEditorToolkit::SpawnTab_Details))
		.SetDisplayName(LOCTEXT("DetailsTab", "Details"))
		.SetGroup(WorkspaceMenuCategory.ToSharedRef());
}

void FPHPAssetEditorToolkit::UnregisterTabSpawners(const TSharedRef<class FTabManager>& InTabManager)
{
	FAssetEditorToolkit::UnregisterTabSpawners(InTabManager);
	InTabManager->UnregisterTabSpawner(PHPGraphTabId);
	InTabManager->UnregisterTabSpawner(PHPDetailsTabId); // <-- NOUVEAU
}

TSharedRef<SDockTab> FPHPAssetEditorToolkit::SpawnTab_Graph(const FSpawnTabArgs& Args)
{
	return SNew(SDockTab)
		.Label(LOCTEXT("GraphTabTitle", "Graphe PHP"))
		[
			GraphEditorWidget.ToSharedRef() // On injecte notre widget de graphe dans l'onglet
		];
}

TSharedRef<SDockTab> FPHPAssetEditorToolkit::SpawnTab_Details(const FSpawnTabArgs& Args)
{
	return SNew(SDockTab)
		.Label(LOCTEXT("DetailsTabTitle", "Propriétés"))
		[
			DetailsView.ToSharedRef() // On injecte notre panneau de propriétés
		];
}

void FPHPAssetEditorToolkit::OnNodeSelectionChanged(const TSet<class UObject*>& NewSelection)
{
	// Quand on clique sur un nœud, on met à jour le panneau de droite
	if (NewSelection.Num() > 0)
	{
		UObject* SelectedObject = *NewSelection.CreateConstIterator();
		DetailsView->SetObject(SelectedObject);
	}
	else
	{
		// Si on clique dans le vide, on affiche les propriétés de l'Asset global
		DetailsView->SetObject(PHPAsset);
	}
}

void FPHPAssetEditorToolkit::FillToolbar(FToolBarBuilder& ToolbarBuilder)
{
	ToolbarBuilder.BeginSection("Compilation");
	ToolbarBuilder.AddToolBarButton(
		FUIAction(FExecuteAction::CreateSP(this, &FPHPAssetEditorToolkit::CompilePHP)),
		NAME_None,
		FText::FromString("Compiler le PHP"),
		FText::FromString("Génère le fichier PHP à partir du graphe."),
		FSlateIcon(FAppStyle::GetAppStyleSetName(), "LevelEditor.Recompile") // Une icône de compilation native d'Unreal
	);
	ToolbarBuilder.EndSection();
}

void FPHPAssetEditorToolkit::CompilePHP()
{
	if (!PHPAsset || !PHPAsset->Graph) return;

	FString FinalCode = TEXT("<?php\n\n");

	// Trouver le nœud Begin
	UEdGraphNode_PHPBegin* BeginNode = nullptr;
	for (UEdGraphNode* Node : PHPAsset->Graph->Nodes)
	{
		if (UEdGraphNode_PHPBegin* N = Cast<UEdGraphNode_PHPBegin>(Node))
		{
			BeginNode = N;
			break;
		}
	}

	if (!BeginNode) return;

	// On lance la compilation récursive à partir du nœud Begin
	FinalCode += CompileNodeChain(BeginNode);

	FinalCode += TEXT("\n?>");

	// Utilisation de notre nouvelle fonction pour obtenir le bon chemin !
	FString FilePath = PHPAsset->GetExportFilePath();

	// FFileHelper gère automatiquement la création des sous-dossiers manquants
	if (FFileHelper::SaveStringToFile(FinalCode, *FilePath))
	{
		UE_LOG(LogTemp, Warning, TEXT("Compilation réussie ! Fichier : %s"), *FilePath);
	}
}

FString FPHPAssetEditorToolkit::CompileNodeChain(UEdGraphNode* StartNode)
{
	FString ChainCode = "";
	UEdGraphNode* CurrentNode = StartNode;

	while (CurrentNode)
	{
		UEdGraphNode_PHPBase* PHPNode = Cast<UEdGraphNode_PHPBase>(CurrentNode);
		if (!PHPNode) break;

		// --- CAS SPÉCIAL : LE NŒUD IF (Branch) ---
		// Comme il a plusieurs sorties, il casse la ligne droite habituelle
		if (CurrentNode->GetClass()->GetName().Contains("PHPBranch"))
		{
			// On génère le bloc If
			FString Condition = PHPNode->GetConnectedPinValue(FName("Condition"));
			if (Condition == "null" || Condition.IsEmpty()) Condition = "false";

			ChainCode += FString::Printf(TEXT("if (%s) {\n"), *Condition);

			// Parcours de la branche True
			if (UEdGraphPin* TruePin = CurrentNode->FindPin(TEXT("True"), EGPD_Output))
			{
				if (TruePin->LinkedTo.Num() > 0)
					ChainCode += CompileNodeChain(TruePin->LinkedTo[0]->GetOwningNode());
			}

			ChainCode += TEXT("} else {\n");

			// Parcours de la branche False
			if (UEdGraphPin* FalsePin = CurrentNode->FindPin(TEXT("False"), EGPD_Output))
			{
				if (FalsePin->LinkedTo.Num() > 0)
					ChainCode += CompileNodeChain(FalsePin->LinkedTo[0]->GetOwningNode());
			}

			ChainCode += TEXT("}\n");

			// Un Branch termine ce tronçon d'exécution (la suite se trouve dans True ou False)
			break;
		}
		// --- CAS SPÉCIAL : LE NŒUD FOREACH ASSOCIATIF (à tester en premier !) ---
		else if (UEdGraphNode_PHPForeachAsso* ForeachAssoNode = Cast<UEdGraphNode_PHPForeachAsso>(CurrentNode))
		{
			FString TargetArray = ForeachAssoNode->GetConnectedPinValue(FName("Array"));
			if (TargetArray == "null" || TargetArray.IsEmpty()) TargetArray = "[]";

			FString KeyVar = "$" + ForeachAssoNode->KeyName;
			FString ValVar = "$" + ForeachAssoNode->ValueName;

			ChainCode += FString::Printf(TEXT("foreach (%s as %s => %s) {\n"), *TargetArray, *KeyVar, *ValVar);

			if (UEdGraphPin* LoopPin = CurrentNode->FindPin(TEXT("Loop Body"), EGPD_Output))
			{
				if (LoopPin->LinkedTo.Num() > 0) ChainCode += CompileNodeChain(LoopPin->LinkedTo[0]->GetOwningNode());
			}

			ChainCode += TEXT("}\n");

			if (UEdGraphPin* CompletedPin = CurrentNode->FindPin(TEXT("Completed"), EGPD_Output))
			{
				if (CompletedPin->LinkedTo.Num() > 0) ChainCode += CompileNodeChain(CompletedPin->LinkedTo[0]->GetOwningNode());
			}
			break;
		}
		// --- CAS SPÉCIAL : LE NŒUD FOREACH SIMPLE ---
		else if (UEdGraphNode_PHPForeach* ForeachNode = Cast<UEdGraphNode_PHPForeach>(CurrentNode))
		{
			FString TargetArray = ForeachNode->GetConnectedPinValue(FName("Array"));
			if (TargetArray == "null" || TargetArray.IsEmpty()) TargetArray = "[]";

			FString ValVar = "$" + ForeachNode->ValueName;

			ChainCode += FString::Printf(TEXT("foreach (%s as %s) {\n"), *TargetArray, *ValVar);

			if (UEdGraphPin* LoopPin = CurrentNode->FindPin(TEXT("Loop Body"), EGPD_Output))
			{
				if (LoopPin->LinkedTo.Num() > 0) ChainCode += CompileNodeChain(LoopPin->LinkedTo[0]->GetOwningNode());
			}

			ChainCode += TEXT("}\n");

			if (UEdGraphPin* CompletedPin = CurrentNode->FindPin(TEXT("Completed"), EGPD_Output))
			{
				if (CompletedPin->LinkedTo.Num() > 0) ChainCode += CompileNodeChain(CompletedPin->LinkedTo[0]->GetOwningNode());
			}
			break;
		}
		else
		{
			// Nœuds normaux (Begin, SetVar, Echo...)
			ChainCode += PHPNode->GeneratePHPCode();
		}

		// Arrêt propre si on croise un End
		if (CurrentNode->GetClass()->GetName().Contains("PHPEnd")) break;

		// Passer au nœud "Out" standard
		UEdGraphPin* OutExecPin = CurrentNode->FindPin(TEXT("Out"), EGPD_Output);
		if (OutExecPin && OutExecPin->LinkedTo.Num() > 0)
		{
			CurrentNode = OutExecPin->LinkedTo[0]->GetOwningNode();
		}
		else
		{
			CurrentNode = nullptr;
		}
	}

	return ChainCode;
}

void FPHPAssetEditorToolkit::CreateCommandList()
{
	if (GraphEditorCommands.IsValid()) return;
	GraphEditorCommands = MakeShareable(new FUICommandList);

	GraphEditorCommands->MapAction(FGenericCommands::Get().Delete,
		FExecuteAction::CreateRaw(this, &FPHPAssetEditorToolkit::DeleteSelectedNodes),
		FCanExecuteAction::CreateRaw(this, &FPHPAssetEditorToolkit::CanDeleteNodes));

	// -- NOUVEAU : Mapping des commandes standard --
	GraphEditorCommands->MapAction(FGenericCommands::Get().Copy,
		FExecuteAction::CreateRaw(this, &FPHPAssetEditorToolkit::CopySelectedNodes),
		FCanExecuteAction::CreateRaw(this, &FPHPAssetEditorToolkit::CanCopyNodes));

	GraphEditorCommands->MapAction(FGenericCommands::Get().Paste,
		FExecuteAction::CreateRaw(this, &FPHPAssetEditorToolkit::PasteNodes),
		FCanExecuteAction::CreateRaw(this, &FPHPAssetEditorToolkit::CanPasteNodes));

	GraphEditorCommands->MapAction(FGenericCommands::Get().Cut,
		FExecuteAction::CreateRaw(this, &FPHPAssetEditorToolkit::CutSelectedNodes),
		FCanExecuteAction::CreateRaw(this, &FPHPAssetEditorToolkit::CanCutNodes));

	GraphEditorCommands->MapAction(FGenericCommands::Get().Duplicate,
		FExecuteAction::CreateRaw(this, &FPHPAssetEditorToolkit::DuplicateNodes),
		FCanExecuteAction::CreateRaw(this, &FPHPAssetEditorToolkit::CanDuplicateNodes));
}

bool FPHPAssetEditorToolkit::CanDeleteNodes() const
{
	// On autorise la suppression uniquement si le graphe est valide et qu'au moins un élément est sélectionné
	return GraphEditorWidget.IsValid() && GraphEditorWidget->GetSelectedNodes().Num() > 0;
}

void FPHPAssetEditorToolkit::DeleteSelectedNodes()
{
	if (!GraphEditorWidget.IsValid()) return;

	// Crée une "Transaction" pour que l'action soit annulable (Ctrl+Z)
	const FScopedTransaction Transaction(FText::FromString("Supprimer un noeud PHP"));

	// On indique au graphe qu'il va être modifié
	PHPAsset->Graph->Modify();

	// On récupère la liste des éléments sélectionnés (nœuds, commentaires, etc.)
	const FGraphPanelSelectionSet SelectedNodes = GraphEditorWidget->GetSelectedNodes();

	// On vide la sélection de l'interface avant de détruire les éléments en mémoire
	GraphEditorWidget->ClearSelectionSet();

	// On parcourt tout ce qu'on veut supprimer
	for (UObject* NodeObj : SelectedNodes)
	{
		if (UEdGraphNode* Node = Cast<UEdGraphNode>(NodeObj))
		{
			// Vérifie si ce nœud spécifique a le droit d'être supprimé 
			// (Par défaut CanUserDeleteNode() retourne true pour tous les UEdGraphNode)
			if (Node->CanUserDeleteNode())
			{
				Node->Modify();
				Node->DestroyNode(); // Détruit le nœud et débranche ses fils
			}
		}
	}
}

bool FPHPAssetEditorToolkit::CanCopyNodes() const
{
	// On peut copier s'il y a au moins un noeud sélectionné
	return GraphEditorWidget.IsValid() && GraphEditorWidget->GetSelectedNodes().Num() > 0;
}

bool FPHPAssetEditorToolkit::CanCutNodes() const { return CanCopyNodes(); }
bool FPHPAssetEditorToolkit::CanDuplicateNodes() const { return CanCopyNodes(); }

bool FPHPAssetEditorToolkit::CanPasteNodes() const
{
	FString ClipboardContent;
	FPlatformApplicationMisc::ClipboardPaste(ClipboardContent);
	// On peut coller si le presse-papier contient bien des noeuds d'Unreal
	return FEdGraphUtilities::CanImportNodesFromText(PHPAsset->Graph, ClipboardContent);
}

void FPHPAssetEditorToolkit::CopySelectedNodes()
{
	FGraphPanelSelectionSet SelectedNodes = GraphEditorWidget->GetSelectedNodes();
	FString ExportedText;

	// Convertit la sélection en une chaine de texte lisible
	FEdGraphUtilities::ExportNodesToText(SelectedNodes, ExportedText);

	// Copie le texte dans le presse-papiers de Windows/Mac
	FPlatformApplicationMisc::ClipboardCopy(*ExportedText);
}

void FPHPAssetEditorToolkit::CutSelectedNodes()
{
	CopySelectedNodes();
	DeleteSelectedNodes();
}

void FPHPAssetEditorToolkit::DuplicateNodes()
{
	CopySelectedNodes();
	PasteNodes();
}

void FPHPAssetEditorToolkit::PasteNodes()
{
	if (!GraphEditorWidget.IsValid()) return;

	FVector2D PasteLocation = GraphEditorWidget->GetPasteLocation();
	FString ClipboardContent;
	FPlatformApplicationMisc::ClipboardPaste(ClipboardContent);

	const FScopedTransaction Transaction(FText::FromString(TEXT("Coller des noeuds PHP")));
	PHPAsset->Graph->Modify();
	GraphEditorWidget->ClearSelectionSet(); // Nettoie la sélection avant de coller

	TSet<UEdGraphNode*> PastedNodes;
	// Convertit le texte du presse-papiers en vrais objets UEdGraphNode
	FEdGraphUtilities::ImportNodesFromText(PHPAsset->Graph, ClipboardContent, PastedNodes);

	// On calcule le centre des noeuds collés pour les décaler proprement à l'endroit de la souris
	FVector2D AvgNodePosition(0.0f, 0.0f);
	for (UEdGraphNode* Node : PastedNodes)
	{
		AvgNodePosition.X += Node->NodePosX;
		AvgNodePosition.Y += Node->NodePosY;
	}
	if (PastedNodes.Num() > 0)
	{
		float InvNumNodes = 1.0f / float(PastedNodes.Num());
		AvgNodePosition.X *= InvNumNodes;
		AvgNodePosition.Y *= InvNumNodes;
	}

	// Déplacement et enregistrement des nouveaux noeuds
	for (UEdGraphNode* Node : PastedNodes)
	{
		Node->NodePosX = (Node->NodePosX - AvgNodePosition.X) + PasteLocation.X;
		Node->NodePosY = (Node->NodePosY - AvgNodePosition.Y) + PasteLocation.Y;

		Node->SnapToGrid(16);
		Node->CreateNewGuid(); // IMPORTANT : Chaque noeud doit avoir un ID unique !

		GraphEditorWidget->SetNodeSelection(Node, true); // Sélectionne le noeud fraichement collé
	}

	PHPAsset->Graph->NotifyGraphChanged(); // Actualise l'interface
}

#undef LOCTEXT_NAMESPACE