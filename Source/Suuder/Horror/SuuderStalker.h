#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "TimerManager.h"
#include "SuuderStalker.generated.h"

class UPawnSensingComponent;
class UStaticMeshComponent;

UCLASS()
class SUUDER_API ASuuderStalker : public ACharacter {
    GENERATED_BODY()
public:
    ASuuderStalker();
protected:
    virtual void BeginPlay() override;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Suuder|AI")
    TObjectPtr<UPawnSensingComponent> Sensing;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Suuder|AI")
    TObjectPtr<UStaticMeshComponent> ShadowBody;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Suuder|AI")
    TObjectPtr<UStaticMeshComponent> ShadowHead;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Suuder|AI")
    float LoseInterestAfterSeconds = 8.0f;
    UFUNCTION()
    void OnSeePlayer(APawn* SeenPawn);
    UFUNCTION()
    void OnHearPlayer(APawn* HeardPawn, const FVector& Location, float Loudness);
    void ForgetPlayer();
    FTimerHandle ForgetTimer;
    TWeakObjectPtr<APawn> TargetPawn;
};