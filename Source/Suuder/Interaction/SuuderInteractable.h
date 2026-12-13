#pragma once
#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "SuuderInteractable.generated.h"

UINTERFACE(BlueprintType)
class USuuderInteractable : public UInterface {
    GENERATED_BODY()
};

class SUUDER_API ISuuderInteractable {
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Suuder|Interaction")
    void OnSuuderInteract(AActor* Interactor);
};
