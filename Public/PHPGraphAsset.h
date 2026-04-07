// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "PHPGraphAsset.generated.h"

// Déclaration anticipée pour éviter les inclusions circulaires
class UEdGraphPHP;

/**
 * L'Asset principal qui sera sauvegardé dans le Content Browser.
 * Il sert de conteneur pour notre graphe PHP.
 */
UCLASS(BlueprintType)
class UNREALTRANSPILATOR_API UPHPGraphAsset : public UObject
{
	GENERATED_BODY()

public:

	// Le graphe visuel qui contiendra tous nos nœuds
	UPROPERTY()
	TObjectPtr<UEdGraphPHP> Graph;

	// Fonction utilitaire pour récupérer le chemin absolu du fichier PHP final
	FString GetExportFilePath() const;
};