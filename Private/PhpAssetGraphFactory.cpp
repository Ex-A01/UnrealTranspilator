// Fill out your copyright notice in the Description page of Project Settings.

#include "PhpAssetGraphFactory.h"
#include "PHPGraphAsset.h" // ATTENTION : Assure-toi que c'est bien le nom de ton fichier Asset !

UPhpAssetGraphFactory::UPhpAssetGraphFactory()
{
	// On indique à la Factory quelle classe elle est censée instancier
	SupportedClass = UPHPGraphAsset::StaticClass();

	bCreateNew = true;
	bEditAfterNew = true; // Permet de renommer le fichier juste après sa création
}

UObject* UPhpAssetGraphFactory::FactoryCreateNew(UClass* InClass, UObject* InParent, FName InName, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn)
{
	// Création de l'Asset
	return NewObject<UPHPGraphAsset>(InParent, InClass, InName, Flags);
}

bool UPhpAssetGraphFactory::ShouldShowInNewMenu() const
{
	return true;
}