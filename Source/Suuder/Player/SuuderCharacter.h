#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SuuderCharacter.generated.h"

class UCameraComponent;
class USpotLightComponent;\nclass USuuderHUDWidget;

UCLASS()
class SUUDER_API ASuuderCharacter : public ACharacter {
    GENERATED_BODY()
public:
    ASuuderCharacter();
    virtual void Tick(float DeltaSeconds) override;

    UFUNCTION(BlueprintPure, Category="Suuder|Equipment")
    float GetBatteryFraction() const;

    UFUNCTION(BlueprintPure, Category="Suuder|Equipment")
    bool IsFlashlightOn() const { return bFlashlightOn; }\n\n    const TArray<FText>& GetEvidenceJournalEntries() const { return EvidenceJournalEntries; }

    UFUNCTION(BlueprintCallable, Category="Suuder|Equipment")
    void AddBattery(float Seconds);

    UFUNCTION(BlueprintCallable, Category="Suuder|Journal")
    void CollectEvidence(FName EvidenceId, const FText& Title, const FText& Description);

protected:
    virtual void BeginPlay() override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    void MoveForward(float Value);
    void MoveRight(float Value);
    void ToggleFlashlight();
    void Interact();
    void ShowJournal();
    void SaveProgress();
    void LoadProgress();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Suuder|Camera")
    TObjectPtr<UCameraComponent> FirstPersonCamera;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Suuder|Equipment")
    TObjectPtr<USpotLightComponent> Flashlight;\n\n    UPROPERTY()\n    TObjectPtr<USuuderHUDWidget> HUDWidget;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Suuder|Equipment", meta=(ClampMin="1.0"))
    float MaxBatterySeconds = 420.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Suuder|Interaction", meta=(ClampMin="50.0"))
    float InteractionDistance = 250.0f;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Suuder|Journal")
    TArray<FName> CollectedEvidenceIds;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Suuder|Journal")
    TArray<FText> EvidenceJournalEntries;

    float BatterySeconds = 420.0f;
    bool bFlashlightOn = false;
};