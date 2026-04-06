// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Factories/Factory.h"
#include "PhpAssetGraphFactory.generated.h"

/**
 * Factory permettant de créer un nouvel asset PHP depuis le Content Browser.
 */
UCLASS()
class UNREALTRANSPILATOR_API UPhpAssetGraphFactory : public UFactory
{
	GENERATED_BODY()

public:
	UPhpAssetGraphFactory();

	// Surcharge de la fonction qui crée l'objet en mémoire
	virtual UObject* FactoryCreateNew(UClass* InClass, UObject* InParent, FName InName, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn) override;

	// Permet d'afficher l'asset dans le menu contextuel (clic droit)
	virtual bool ShouldShowInNewMenu() const override;
};