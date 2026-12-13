#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SuuderHUDWidget.generated.h"

class UTextBlock;
class UBorder;
class ASuuderCharacter;

UCLASS()
class SUUDER_API USuuderHUDWidget : public UUserWidget {
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintCallable, Category="Suuder|HUD")
    void ToggleJournal();
    void ShowDialogue(const FText& Speaker, const FText& Dialogue, const FText& ChoiceOne, const FText& ChoiceTwo);
    void HideDialogue();

    UFUNCTION(BlueprintCallable, Category="Suuder|HUD")
    void SetObjective(const FText& Objective);

protected:
    virtual void NativeConstruct() override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
    UPROPERTY()
    TObjectPtr<UTextBlock> StatusText;

    UPROPERTY()
    TObjectPtr<UTextBlock> ObjectiveText;

    UPROPERTY()
    TObjectPtr<UTextBlock> JournalText;

    UPROPERTY()
    TObjectPtr<UBorder> JournalPanel;

    bool bJournalVisible = false;
    TWeakObjectPtr<ASuuderCharacter> CachedPlayer;
    void RefreshJournal();
};