#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SuuderCharacter.generated.h"

class UCameraComponent;
class USpotLightComponent;
class USuuderHUDWidget;\nclass ASuuderStoryBeat;

UCLASS()
class SUUDER_API ASuuderCharacter : public ACharacter {
    GENERATED_BODY()
public:
    ASuuderCharacter();
    virtual void Tick(float DeltaSeconds) override;

    UFUNCTION(BlueprintPure, Category="Suuder|Equipment")
    float GetBatteryFraction() const;

    UFUNCTION(BlueprintPure, Category="Suuder|Equipment")
    bool IsFlashlightOn() const { return bFlashlightOn; }

    const TArray<FText>& GetEvidenceJournalEntries() const { return EvidenceJournalEntries; }\n    void BeginStoryDialogue(ASuuderStoryBeat* Beat, const FText& Speaker, const FText& Dialogue, const FText& ChoiceOne, const FText& ChoiceTwo);\n    void EndStoryDialogue();\n    void RecordStoryChoice(FName BeatId, int32 ChoiceIndex);\n    void SetCurrentObjective(const FText& Objective);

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
    void ShowJournal();\n    void ChooseStoryOptionOne();\n    void ChooseStoryOptionTwo();
    void SaveProgress();
    void LoadProgress();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Suuder|Camera")
    TObjectPtr<UCameraComponent> FirstPersonCamera;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Suuder|Equipment")
    TObjectPtr<USpotLightComponent> Flashlight;

    UPROPERTY()
    TObjectPtr<USuuderHUDWidget> HUDWidget;\n\n    TWeakObjectPtr<ASuuderStoryBeat> ActiveStoryBeat;\n\n    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Suuder|Story")\n    TArray<FName> ResolvedStoryBeatIds;\n\n    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Suuder|Story")\n    TArray<int32> StoryChoices;\n\n    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Suuder|Story")\n    FText CurrentObjective = FText::FromString(TEXT("Замын төгсгөлд буй гэрт хүр."));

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