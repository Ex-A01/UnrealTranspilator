#pragma once

#include "CoreMinimal.h"
#include "EdGraph/EdGraphSchema.h"
#include "EdGraphSchemaPHP.generated.h"

/** Action pour faire spawner un nouveau nœud PHP dans le graphe */
USTRUCT()
struct FPHPGraphSchemaAction_NewNode : public FEdGraphSchemaAction
{
	GENERATED_BODY()

	// Pointeur vers le nœud qu'on veut créer
	UPROPERTY()
	class UEdGraphNode_PHPBase* NodeTemplate;

	FPHPGraphSchemaAction_NewNode() : NodeTemplate(nullptr) {}
	FPHPGraphSchemaAction_NewNode(FText InNodeCategory, FText InMenuDesc, FText InToolTip, const int32 InGrouping)
		: FEdGraphSchemaAction(MoveTemp(InNodeCategory), MoveTemp(InMenuDesc), MoveTemp(InToolTip), InGrouping), NodeTemplate(nullptr) {
	}

	// Fonction appelée quand on clique sur l'action dans le menu
	virtual UEdGraphNode* PerformAction(class UEdGraph* ParentGraph, UEdGraphPin* FromPin, const FVector2D Location, bool bSelectNewNode = true) override;
};


UCLASS()
class UNREALTRANSPILATOR_API UEdGraphSchemaPHP : public UEdGraphSchema
{
	GENERATED_BODY()

public:
	// Fonction qui peuple le menu du clic droit
	virtual void GetGraphContextActions(FGraphContextMenuBuilder& ContextMenuBuilder) const override;

	// Définit la couleur des connecteurs selon leur type
	virtual FLinearColor GetPinTypeColor(const FEdGraphPinType& PinType) const override;

	// Définit si deux pins ont le droit d'être connectés
	virtual const FPinConnectionResponse CanCreateConnection(const UEdGraphPin* A, const UEdGraphPin* B) const override;
};