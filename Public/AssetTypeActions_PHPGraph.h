#pragma once

#include "CoreMinimal.h"
#include "AssetTypeActions_Base.h"

/**
 * Cette classe définit comment notre Asset "PHPGraphAsset" se comporte et s'affiche dans l'éditeur.
 */
class FAssetTypeActions_PHPGraph : public FAssetTypeActions_Base
{
public:
	// Constructeur pour stocker notre catégorie personnalisée
	FAssetTypeActions_PHPGraph(EAssetTypeCategories::Type InAssetCategory);

	// --- FAssetTypeActions_Base Interface ---

	// Le nom affiché sous l'icône de l'asset
	virtual FText GetName() const override;

	// La couleur de la petite barre en bas de l'icône de l'asset (Bleu PHP !)
	virtual FColor GetTypeColor() const override;

	// On indique à quel Asset cette classe s'applique
	virtual UClass* GetSupportedClass() const override;

	// La catégorie dans laquelle il apparaîtra (clic droit)
	virtual uint32 GetCategories() override;

	virtual void OpenAssetEditor(const TArray<UObject*>& InObjects, TSharedPtr<class IToolkitHost> EditWithinLevelEditor = TSharedPtr<IToolkitHost>()) override;

private:
	// Variable pour stocker notre catégorie "PHP"
	EAssetTypeCategories::Type MyAssetCategory;
};