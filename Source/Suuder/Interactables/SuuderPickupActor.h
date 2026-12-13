#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interaction/SuuderInteractable.h"
#include "SuuderPickupActor.generated.h"

class UStaticMeshComponent;

UENUM(BlueprintType)
enum class ESuuderPickupType : uint8 {
    Battery UMETA(DisplayName="Battery"),
    Evidence UMETA(DisplayName="Evidence")
};

UCLASS()
class SUUDER_API ASuuderPickupActor : public AActor, public ISuuderInteractable {
    GENERATED_BODY()
public:
    ASuuderPickupActor();
    virtual void OnSuuderInteract_Implementation(AActor* Interactor) override;

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Suuder|Pickup")
    TObjectPtr<UStaticMeshComponent> Mesh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Suuder|Pickup")
    ESuuderPickupType PickupType = ESuuderPickupType::Battery;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Suuder|Pickup", meta=(ClampMin="1.0"))
    float BatteryRestoreSeconds = 120.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Suuder|Evidence")
    FName EvidenceId = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Suuder|Evidence")
    FText EvidenceTitle;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Suuder|Evidence", meta=(MultiLine="true"))
    FText EvidenceText;

    bool bConsumed = false;
};