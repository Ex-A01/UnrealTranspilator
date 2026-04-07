#include "EdGraphNode_PHPInt.h"

void UEdGraphNode_PHPInt::AllocateDefaultPins() {
	CreatePin(EGPD_Output, FName("Int"), FName("Value"));
}
FText UEdGraphNode_PHPInt::GetNodeTitle(ENodeTitleType::Type TitleType) const {
	return FText::FromString(FString::Printf(TEXT("Int: %d"), IntValue));
}
FLinearColor UEdGraphNode_PHPInt::GetNodeTitleColor() const {
	return FLinearColor(0.0f, 0.6f, 0.5f); // Vert cyan Unreal
}
FString UEdGraphNode_PHPInt::GeneratePHPCode(UEdGraphPin* FromPin) {
	return FString::Printf(TEXT("%d"), IntValue);
}
#if WITH_EDITOR
void UEdGraphNode_PHPInt::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) {
	Super::PostEditChangeProperty(PropertyChangedEvent);
	if (GetGraph()) GetGraph()->NotifyNodeChanged(this);
}
#endif