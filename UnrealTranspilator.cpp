#include "UnrealTranspilator.h" // Ou le nom de ton header principal
#include "Modules/ModuleManager.h"

// --- AJOUTER CES INCLUDES ---
#include "AssetToolsModule.h"
#include "IAssetTools.h"
#include "AssetTypeActions_PHPGraph.h"
// ----------------------------

// Ton module principal (parfois implémenté via une classe si c'est un plugin)
class FUnrealTranspilatorModule : public FDefaultGameModuleImpl
{
    // On va garder une référence vers notre action pour pouvoir la supprimer à la fermeture
    TSharedPtr<IAssetTypeActions> PHPAssetAction;

    virtual void StartupModule() override
    {
        // 1. On charge le module "AssetTools" d'Unreal
        IAssetTools& AssetTools = FModuleManager::LoadModuleChecked<FAssetToolsModule>("AssetTools").Get();

        // 2. On crée une toute nouvelle catégorie principale "PHP Transpiler"
        EAssetTypeCategories::Type PHPCategory = AssetTools.RegisterAdvancedAssetCategory(FName(TEXT("PHP")), FText::FromString("PHP Transpiler"));

        // 3. On crée notre action et on lui donne cette catégorie
        PHPAssetAction = MakeShareable(new FAssetTypeActions_PHPGraph(PHPCategory));

        // 4. On l'enregistre dans le moteur
        AssetTools.RegisterAssetTypeActions(PHPAssetAction.ToSharedRef());
    }

    virtual void ShutdownModule() override
    {
        // Nettoyage propre quand on ferme l'éditeur
        if (FModuleManager::Get().IsModuleLoaded("AssetTools"))
        {
            IAssetTools& AssetTools = FModuleManager::GetModuleChecked<FAssetToolsModule>("AssetTools").Get();
            if (PHPAssetAction.IsValid())
            {
                AssetTools.UnregisterAssetTypeActions(PHPAssetAction.ToSharedRef());
            }
        }
    }
};

IMPLEMENT_PRIMARY_GAME_MODULE(FUnrealTranspilatorModule, UnrealTranspilator, "UnrealTranspilator");