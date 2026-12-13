#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TimerManager.h"
#include "SuuderAmbientDirector.generated.h"

class USoundBase;

UCLASS()
class SUUDER_API ASuuderAmbientDirector : public AActor {
    GENERATED_BODY()
public:
    ASuuderAmbientDirector();
protected:
    virtual void BeginPlay() override;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Suuder|Audio")
    TArray<TObjectPtr<USoundBase>> AmbientEvents;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Suuder|Audio", meta=(ClampMin="8.0"))
    float MinimumDelay = 18.0f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Suuder|Audio", meta=(ClampMin="10.0"))
    float MaximumDelay = 42.0f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Suuder|Audio")
    float HearingNoiseLoudness = 0.65f;
    void PlayNextEvent();
    FTimerHandle EventTimer;
};