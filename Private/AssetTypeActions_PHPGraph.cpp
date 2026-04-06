#include "AssetTypeActions_PHPGraph.h"
#include "PHPGraphAsset.h"
#include "PHPAssetEditorToolkit.h"

FAssetTypeActions_PHPGraph::FAssetTypeActions_PHPGraph(EAssetTypeCategories::Type InAssetCategory)
	: MyAssetCategory(InAssetCategory)
{
}

FText FAssetTypeActions_PHPGraph::GetName() const
{
	return FText::FromString("Script PHP");
}

FColor FAssetTypeActions_PHPGraph::GetTypeColor() const
{
	// Un beau bleu de l'écosystème PHP (RGB)
	return FColor(119, 123, 179);
}

UClass* FAssetTypeActions_PHPGraph::GetSupportedClass() const
{
	return UPHPGraphAsset::StaticClass();
}

uint32 FAssetTypeActions_PHPGraph::GetCategories()
{
	return MyAssetCategory;
}

void FAssetTypeActions_PHPGraph::OpenAssetEditor(const TArray<UObject*>& InObjects, TSharedPtr<class IToolkitHost> EditWithinLevelEditor)
{
	for (auto ObjIt = InObjects.CreateConstIterator(); ObjIt; ++ObjIt)
	{
		if (UPHPGraphAsset* GraphAsset = Cast<UPHPGraphAsset>(*ObjIt))
		{
			// Au double-clic, on crée une instance de notre nouvelle fenêtre et on l'initialise avec l'Asset
			TSharedRef<FPHPAssetEditorToolkit> NewEditor(new FPHPAssetEditorToolkit());
			NewEditor->Initialize(EToolkitMode::Standalone, EditWithinLevelEditor, GraphAsset);
		}
	}
}