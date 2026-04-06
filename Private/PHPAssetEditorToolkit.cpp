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
// (Assure-toi d'inclure les nœuds qu'on va lire !)
#include "EdGraphNode_PHPBegin.h"
#include "EdGraphNode_PHPEnd.h"
#include "EdGraphNode_PHPEcho.h"
#include "EdGraphNode_PHPString.h"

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

	// 2. Création du Widget GraphEditor
	FGraphAppearanceInfo AppearanceInfo;
	AppearanceInfo.CornerText = FText::FromString("PHP Transpiler Graph");

	// --- CORRECTION : Création de la structure d'événements du graphe ---
	SGraphEditor::FGraphEditorEvents GraphEvents;
	GraphEvents.OnSelectionChanged = SGraphEditor::FOnSelectionChanged::CreateSP(this, &FPHPAssetEditorToolkit::OnNodeSelectionChanged);

	GraphEditorWidget = SNew(SGraphEditor)
		.IsEditable(true)
		.Appearance(AppearanceInfo)
		.GraphToEdit(PHPAsset->Graph)
		.GraphEvents(GraphEvents); // <-- On injecte nos événements ici !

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

	// 1. Initialisation de notre texte de sortie
	FString FinalCode = TEXT("<?php\n\n");

	// 2. Trouver le nœud de départ (PHP : Begin)
	UEdGraphNode_PHPBegin* BeginNode = nullptr;
	for (UEdGraphNode* Node : PHPAsset->Graph->Nodes)
	{
		if (UEdGraphNode_PHPBegin* N = Cast<UEdGraphNode_PHPBegin>(Node))
		{
			BeginNode = N;
			break;
		}
	}

	if (!BeginNode)
	{
		// S'il n'y a pas de Begin, on s'arrête là !
		UE_LOG(LogTemp, Warning, TEXT("Erreur de compilation : Nœud Begin introuvable !"));
		return;
	}

	// 3. Parcourir le graphe en suivant les fils d'exécution ("Out")
	UEdGraphNode* CurrentNode = BeginNode;
	while (CurrentNode)
	{
		// Si c'est un nœud PHP, on lui demande simplement son code !
		if (UEdGraphNode_PHPBase* PHPNode = Cast<UEdGraphNode_PHPBase>(CurrentNode))
		{
			FinalCode += PHPNode->GeneratePHPCode();
		}

		// Est-ce qu'on est sur le nœud End ? Si oui, on ferme la balise et on quitte.
		if (CurrentNode->IsA(UEdGraphNode_PHPEnd::StaticClass()))
		{
			FinalCode += TEXT("\n?>");
			break;
		}

		// --- PASSER AU NŒUD D'EXÉCUTION SUIVANT ---
		UEdGraphPin* OutExecPin = CurrentNode->FindPin(TEXT("Out"), EGPD_Output);
		if (OutExecPin && OutExecPin->LinkedTo.Num() > 0)
		{
			CurrentNode = OutExecPin->LinkedTo[0]->GetOwningNode();
		}
		else
		{
			CurrentNode = nullptr; // Fin de la chaîne (fil coupé)
		}
	}

	// 4. Sauvegarder dans un fichier physique
		// Le fichier prendra automatiquement le nom de l'Asset dans l'éditeur
	FString FolderPath = FPaths::ProjectSavedDir() / TEXT("CompiledPHP");
	FString FilePath = FolderPath / (PHPAsset->GetName() + TEXT(".php")); // <-- CORRECTION ICI

	if (FFileHelper::SaveStringToFile(FinalCode, *FilePath))
	{
		UE_LOG(LogTemp, Warning, TEXT("Compilation réussie ! Fichier sauvegardé ici : %s"), *FilePath);
	}
}

#undef LOCTEXT_NAMESPACE