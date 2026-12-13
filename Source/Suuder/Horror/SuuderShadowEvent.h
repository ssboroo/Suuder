#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SuuderShadowEvent.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class UPrimitiveComponent;

UCLASS()
class SUUDER_API ASuuderShadowEvent : public AActor {
    GENERATED_BODY()
public:
    ASuuderShadowEvent();

protected:
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Suuder|Horror")
    TObjectPtr<UBoxComponent> Trigger;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Suuder|Horror")
    TObjectPtr<UStaticMeshComponent> Apparition;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Suuder|Horror", meta=(ClampMin="0.1"))
    float RevealDuration = 2.8f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Suuder|Horror")
    bool bDestroyAfterReveal = false;

    UFUNCTION()
    void OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);

    void Conceal();
    FTimerHandle RevealTimer;
    bool bHasTriggered = false;
};