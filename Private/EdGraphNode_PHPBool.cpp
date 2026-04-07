// --- CPP (.cpp) ---
#include "EdGraphNode_PHPBool.h"

void UEdGraphNode_PHPBool::AllocateDefaultPins() {
	CreatePin(EGPD_Output, FName("bool"), FName("Value"));
}
FText UEdGraphNode_PHPBool::GetNodeTitle(ENodeTitleType::Type TitleType) const {
	return FText::FromString(FString::Printf(TEXT("Bool: %s"), bBoolValue ? TEXT("True") : TEXT("False")));
}
FLinearColor UEdGraphNode_PHPBool::GetNodeTitleColor() const {
	return FLinearColor(0.8f, 0.0f, 0.0f); // Rouge foncé Unreal
}
FString UEdGraphNode_PHPBool::GeneratePHPCode(UEdGraphPin* FromPin) {
	return bBoolValue ? TEXT("true") : TEXT("false");
}
#if WITH_EDITOR
void UEdGraphNode_PHPBool::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) {
	Super::PostEditChangeProperty(PropertyChangedEvent);
	if (GetGraph()) GetGraph()->NotifyNodeChanged(this);
}
#endif