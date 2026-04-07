#include "EdGraphNode_PHPSuperglobal.h"

void UEdGraphNode_PHPSuperglobal::AllocateDefaultPins()
{
	// Entrée : le nom de la clé (ex: brancher un noeud String 'id' ici)
	CreatePin(EGPD_Input, FName("String"), FName("Key"));

	// Sortie : la valeur récupérée
	CreatePin(EGPD_Output, FName("wildcard"), FName("Value"));
}

FText UEdGraphNode_PHPSuperglobal::GetNodeTitle(ENodeTitleType::Type TitleType) const
{
	switch (SuperglobalType)
	{
	case EPHPSuperglobalType::GET:		return FText::FromString(TEXT("Superglobal: $_GET"));
	case EPHPSuperglobalType::POST:		return FText::FromString(TEXT("Superglobal: $_POST"));
	case EPHPSuperglobalType::SESSION:	return FText::FromString(TEXT("Superglobal: $_SESSION"));
	case EPHPSuperglobalType::COOKIE:	return FText::FromString(TEXT("Superglobal: $_COOKIE"));
	case EPHPSuperglobalType::SERVER:	return FText::FromString(TEXT("Superglobal: $_SERVER"));
	default:							return FText::FromString(TEXT("Superglobal"));
	}
}

FLinearColor UEdGraphNode_PHPSuperglobal::GetNodeTitleColor() const
{
	return FLinearColor(0.1f, 0.2f, 0.8f); // Bleu profond et web
}

FString UEdGraphNode_PHPSuperglobal::GeneratePHPCode(UEdGraphPin* FromPin)
{
	FString KeyName = GetConnectedPinValue(FName("Key"));

	// Sécurité si rien n'est branché sur la clé
	if (KeyName == "null" || KeyName.IsEmpty()) KeyName = TEXT("''");

	FString Prefix = "";
	switch (SuperglobalType)
	{
	case EPHPSuperglobalType::GET:		Prefix = TEXT("$_GET"); break;
	case EPHPSuperglobalType::POST:		Prefix = TEXT("$_POST"); break;
	case EPHPSuperglobalType::SESSION:	Prefix = TEXT("$_SESSION"); break;
	case EPHPSuperglobalType::COOKIE:	Prefix = TEXT("$_COOKIE"); break;
	case EPHPSuperglobalType::SERVER:	Prefix = TEXT("$_SERVER"); break;
	}

	// Génère par exemple : $_POST['email']
	return FString::Printf(TEXT("%s[%s]"), *Prefix, *KeyName);
}

#if WITH_EDITOR
void UEdGraphNode_PHPSuperglobal::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);
	FName PropertyName = (PropertyChangedEvent.Property != nullptr) ? PropertyChangedEvent.Property->GetFName() : NAME_None;
	if (PropertyName == GET_MEMBER_NAME_CHECKED(UEdGraphNode_PHPSuperglobal, SuperglobalType))
	{
		if (GetGraph()) GetGraph()->NotifyNodeChanged(this);
	}
}
#endif