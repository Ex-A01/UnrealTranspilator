#pragma once

#include "CoreMinimal.h"
#include "Toolkits/AssetEditorToolkit.h"

class IDetailsView;
class UPHPGraphAsset;
class SGraphEditor;

class FPHPAssetEditorToolkit : public FAssetEditorToolkit
{
public:
	// Fonction d'initialisation appelée lors du double-clic
	void Initialize(const EToolkitMode::Type Mode, const TSharedPtr<class IToolkitHost>& InitToolkitHost, UPHPGraphAsset* InAsset);

	// --- FAssetEditorToolkit Interface ---
	virtual FName GetToolkitFName() const override { return FName("PHPAssetEditor"); }
	virtual FText GetBaseToolkitName() const override { return FText::FromString("Editeur PHP"); }
	virtual FString GetWorldCentricTabPrefix() const override { return "PHPAssetEditor"; }
	virtual FLinearColor GetWorldCentricTabColorScale() const override { return FLinearColor(0.0f, 0.3f, 0.8f, 0.5f); }

	virtual void RegisterTabSpawners(const TSharedRef<class FTabManager>& InTabManager) override;
	virtual void UnregisterTabSpawners(const TSharedRef<class FTabManager>& InTabManager) override;

private:
	// La fonction qui génère la zone où le graphe est dessiné
	TSharedRef<SDockTab> SpawnTab_Graph(const FSpawnTabArgs& Args);

	// Pointeur vers notre Asset en cours d'édition
	UPHPGraphAsset* PHPAsset;

	// Le widget de l'éditeur de graphe
	TSharedPtr<SGraphEditor> GraphEditorWidget;

	// Génère l'onglet des propriétés
	TSharedRef<SDockTab> SpawnTab_Details(const FSpawnTabArgs& Args);

	// Appelée quand on clique sur un nœud dans le graphe
	void OnNodeSelectionChanged(const TSet<class UObject*>& NewSelection);

	// Le widget du panneau des propriétés
	TSharedPtr<IDetailsView> DetailsView;

	// La fonction magique qui va générer le code
	void CompilePHP();

	// Fonction pour ajouter notre bouton dans la barre d'outils
	void FillToolbar(class FToolBarBuilder& ToolbarBuilder);

	// Fonction récursive pour parcourir le flux d'exécution
	FString CompileNodeChain(UEdGraphNode* StartNode);

	// --- NOUVEAU : Commandes du Graphe (Suppression, Copier/Coller, etc.) ---
	TSharedPtr<FUICommandList> GraphEditorCommands;

	// Initialise la liste des commandes
	void CreateCommandList();

	// Exécutée quand on appuie sur "Suppr"
	void DeleteSelectedNodes();

	// Vérifie si on a le droit d'appuyer sur "Suppr"
	bool CanDeleteNodes() const;

	// --- NOUVEAU : Commandes du presse-papiers ---
	void CopySelectedNodes();
	bool CanCopyNodes() const;

	void PasteNodes();
	bool CanPasteNodes() const;

	void CutSelectedNodes();
	bool CanCutNodes() const;

	void DuplicateNodes();
	bool CanDuplicateNodes() const;
};