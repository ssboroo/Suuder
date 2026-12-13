#pragma once
#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "SuuderSaveGame.generated.h"

UCLASS()
class SUUDER_API USuuderSaveGame : public USaveGame {
    GENERATED_BODY()
public:
    UPROPERTY(VisibleAnywhere, Category="Suuder|Save", SaveGame)
    FTransform PlayerTransform = FTransform::Identity;

    UPROPERTY(VisibleAnywhere, Category="Suuder|Save", SaveGame)
    float BatterySeconds = 420.0f;

    UPROPERTY(VisibleAnywhere, Category="Suuder|Save", SaveGame)
    bool bFlashlightOn = false;

    UPROPERTY(VisibleAnywhere, Category="Suuder|Save", SaveGame)
    TArray<FName> CollectedEvidenceIds;

    UPROPERTY(VisibleAnywhere, Category="Suuder|Save", SaveGame)
    TArray<FText> EvidenceJournalEntries;

    UPROPERTY(VisibleAnywhere, Category="Suuder|Save", SaveGame)
    FName CurrentObjective = NAME_None;

    UPROPERTY(VisibleAnywhere, Category="Suuder|Save", SaveGame)
    TArray<FName> ResolvedStoryBeatIds;

    UPROPERTY(VisibleAnywhere, Category="Suuder|Save", SaveGame)
    TArray<int32> StoryChoices;
};