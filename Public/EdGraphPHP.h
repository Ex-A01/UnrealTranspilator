// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EdGraph/EdGraph.h"
#include "EdGraphPHP.generated.h"

/**
 * Graphe personnalisé pour notre logique PHP.
 */
UCLASS()
class UNREALTRANSPILATOR_API UEdGraphPHP : public UEdGraph
{
	GENERATED_BODY()

public:
	UEdGraphPHP();
};