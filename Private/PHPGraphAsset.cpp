// Fill out your copyright notice in the Description page of Project Settings.


#include "PHPGraphAsset.h"
#include "EdGraphPHP.h" // On inclut notre classe de graphe personnalisé

#include "Misc/Paths.h"
#include "Misc/PackageName.h"

FString UPHPGraphAsset::GetExportFilePath() const
{
	// Récupère le chemin du dossier de l'asset dans l'éditeur (ex: "/Game/CRUDS")
	FString PackagePath = FPackageName::GetLongPackagePath(GetOutermost()->GetName());

	// On retire le "/Game" pour avoir un chemin propre relatif au projet
	PackagePath.RemoveFromStart(TEXT("/Game"));

	// Le dossier racine de notre export PHP
	FString RootExportFolder = FPaths::ProjectSavedDir() / TEXT("CompiledPHP");

	// On combine la racine + le(s) sous-dossier(s) + le nom du fichier
	FString FullPath = RootExportFolder / PackagePath / (GetName() + TEXT(".php"));

	return FullPath;
}