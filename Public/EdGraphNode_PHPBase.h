#pragma once

#include "CoreMinimal.h"
#include "EdGraph/EdGraphNode.h"
#include "EdGraphNode_PHPBase.generated.h"

UCLASS()
class UNREALTRANSPILATOR_API UEdGraphNode_PHPBase : public UEdGraphNode
{
	GENERATED_BODY()

public:
	// La fonction magique que chaque enfant (Echo, If, etc.) devra surcharger
	virtual FString GeneratePHPCode(UEdGraphPin* FromPin = nullptr);

//protected:
	// Fonction utilitaire : lit la valeur du nœud branché sur un Pin donné
	FString GetConnectedPinValue(FName PinName);
};