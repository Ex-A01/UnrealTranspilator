#include "EdGraphNode_PHPInclude.h"
#include "PHPGraphAsset.h"
#include "Misc/Paths.h"

void UEdGraphNode_PHPInclude::AllocateDefaultPins()
{
	CreatePin(EGPD_Input, FName("exec"), FName("In"));
	CreatePin(EGPD_Output, FName("exec"), FName("Out"));
}

FText UEdGraphNode_PHPInclude::GetNodeTitle(ENodeTitleType::Type TitleType) const
{
	if (ScriptToInclude)
	{
		return FText::FromString(FString::Printf(TEXT("Include : %s"), *ScriptToInclude->GetName()));
	}
	return FText::FromString("Include (Aucun script)");
}

FLinearColor UEdGraphNode_PHPInclude::GetNodeTitleColor() const
{
	return FLinearColor(0.5f, 0.5f, 0.5f); // Gris fonctionnel
}

FString UEdGraphNode_PHPInclude::GeneratePHPCode(UEdGraphPin* FromPin)
{
	if (!ScriptToInclude)
	{
		return TEXT("// AVERTISSEMENT : Noeud Include vide !\n");
	}

	// 1. On récupère l'asset actuellement en cours de compilation (celui qui possède ce nœud)
	UPHPGraphAsset* CurrentAsset = Cast<UPHPGraphAsset>(GetGraph()->GetOuter());
	if (!CurrentAsset) return TEXT("");

	// 2. On récupère les chemins absolus d'exportation des deux fichiers
	FString CurrentFilePath = CurrentAsset->GetExportFilePath();
	FString TargetFilePath = ScriptToInclude->GetExportFilePath();

	// 3. Magie d'Unreal : FPaths::MakePathRelativeTo calcule le chemin de Target DEPUIS le dossier de Current !
	// (Il ajoutera tout seul les "../" si nécessaire !)
	FString CurrentFolderPath = FPaths::GetPath(CurrentFilePath);
	FString RelativePathToTarget = TargetFilePath;

	// Attention: MakePathRelativeTo modifie la variable passée en premier paramètre, 
	// et nécessite que le second paramètre se termine par un '/' pour comprendre que c'est un dossier.
	FPaths::MakePathRelativeTo(RelativePathToTarget, *(CurrentFolderPath + TEXT("/")));

	// 4. On génère le code robuste avec __DIR__ (bonne pratique PHP)
	return FString::Printf(TEXT("require_once __DIR__ . '/%s';\n"), *RelativePathToTarget);
}

#if WITH_EDITOR
void UEdGraphNode_PHPInclude::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);

	FName PropertyName = (PropertyChangedEvent.Property != nullptr) ? PropertyChangedEvent.Property->GetFName() : NAME_None;
	if (PropertyName == GET_MEMBER_NAME_CHECKED(UEdGraphNode_PHPInclude, ScriptToInclude))
	{
		if (GetGraph()) GetGraph()->NotifyNodeChanged(this);
	}
}
#endif