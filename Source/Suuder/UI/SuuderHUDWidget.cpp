#include "UI/SuuderHUDWidget.h"
#include "Player/SuuderCharacter.h"
#include "Components/Border.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "Blueprint/WidgetTree.h"

void USuuderHUDWidget::NativeConstruct() {
    Super::NativeConstruct();
    if (!WidgetTree) return;

    UCanvasPanel* Canvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("HUDCanvas"));
    WidgetTree->RootWidget = Canvas;

    StatusText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("Status"));
    StatusText->SetText(FText::FromString(TEXT("ГАР ЧИЙДЭН  100%  |  SHIFT — ГҮЙХ  |  J — ТЭМДЭГЛЭЛ")));
    StatusText->SetColorAndOpacity(FSlateColor(FLinearColor(0.82f, 0.88f, 0.92f, 0.95f)));
    if (UCanvasPanelSlot* Slot = Canvas->AddChildToCanvas(StatusText)) {
        Slot->SetAnchors(FAnchors(0.0f, 1.0f, 0.0f, 1.0f));
        Slot->SetAlignment(FVector2D(0.0f, 1.0f));
        Slot->SetPosition(FVector2D(36.0f, -34.0f));
        Slot->SetAutoSize(true);
    }

    ObjectiveText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("Objective"));
    ObjectiveText->SetText(FText::FromString(TEXT("ЗОРИЛГО  •  Замын төгсгөлд буй гэрт хүр.")));
    ObjectiveText->SetColorAndOpacity(FSlateColor(FLinearColor(0.95f, 0.82f, 0.62f, 1.0f)));
    if (UCanvasPanelSlot* Slot = Canvas->AddChildToCanvas(ObjectiveText)) {
        Slot->SetAnchors(FAnchors(0.0f, 0.0f, 0.0f, 0.0f));
        Slot->SetPosition(FVector2D(36.0f, 34.0f));
        Slot->SetAutoSize(true);
    }

    JournalPanel = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("JournalPanel"));
    JournalPanel->SetBrushColor(FLinearColor(0.015f, 0.02f, 0.025f, 0.94f));
    JournalPanel->SetPadding(FMargin(28.0f));
    JournalPanel->SetVisibility(ESlateVisibility::Collapsed);
    if (UCanvasPanelSlot* Slot = Canvas->AddChildToCanvas(JournalPanel)) {
        Slot->SetAnchors(FAnchors(0.5f, 0.5f));
        Slot->SetAlignment(FVector2D(0.5f, 0.5f));
        Slot->SetPosition(FVector2D(0.0f, 0.0f));
        Slot->SetSize(FVector2D(680.0f, 480.0f));
    }

    JournalText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("JournalText"));
    JournalText->SetAutoWrapText(true);
    JournalText->SetColorAndOpacity(FSlateColor(FLinearColor(0.88f, 0.86f, 0.79f, 1.0f)));
    JournalText->SetText(FText::FromString(TEXT("ТЭМДЭГЛЭЛ\n\nОдоогоор баримт олдоогүй байна.\n\nJ — ХААХ")));
    JournalPanel->SetContent(JournalText);
}

void USuuderHUDWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime) {
    Super::NativeTick(MyGeometry, InDeltaTime);
    if (!CachedPlayer.IsValid()) {
        CachedPlayer = Cast<ASuuderCharacter>(GetOwningPlayerPawn());
    }
    if (CachedPlayer.IsValid() && StatusText && !bJournalVisible) {
        const int32 Percent = FMath::RoundToInt(CachedPlayer->GetBatteryFraction() * 100.0f);
        StatusText->SetText(FText::Format(
            FText::FromString(TEXT("ГАР ЧИЙДЭН  {0}%    •    E — АВАХ    •    SHIFT — ГҮЙХ    •    J — ТЭМДЭГЛЭЛ")),
            FText::AsNumber(Percent)));
    }
}

void USuuderHUDWidget::ToggleJournal() {
    bJournalVisible = !bJournalVisible;
    if (JournalPanel) JournalPanel->SetVisibility(bJournalVisible ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
    if (bJournalVisible) RefreshJournal();
}

void USuuderHUDWidget::ShowDialogue(const FText& Speaker, const FText& Dialogue, const FText& ChoiceOne, const FText& ChoiceTwo) {
    bJournalVisible = true;
    if (JournalPanel) JournalPanel->SetVisibility(ESlateVisibility::Visible);
    if (JournalText) JournalText->SetText(FText::Format(FText::FromString(TEXT("{0}\n\n{1}\n\n{2}\n{3}")), Speaker, Dialogue, ChoiceOne, ChoiceTwo));
}

void USuuderHUDWidget::HideDialogue() {
    bJournalVisible = false;
    if (JournalPanel) JournalPanel->SetVisibility(ESlateVisibility::Collapsed);
    RefreshJournal();
}

void USuuderHUDWidget::SetObjective(const FText& Objective) {
    if (ObjectiveText) ObjectiveText->SetText(FText::Format(FText::FromString(TEXT("ЗОРИЛГО  •  {0}")), Objective));
}

void USuuderHUDWidget::RefreshJournal() {
    if (!JournalText) return;
    if (!CachedPlayer.IsValid()) CachedPlayer = Cast<ASuuderCharacter>(GetOwningPlayerPawn());
    if (!CachedPlayer.IsValid()) return;
    const TArray<FText>& Entries = CachedPlayer->GetEvidenceJournalEntries();
    FString Body = TEXT("ТЭМДЭГЛЭЛ\n\n");
    if (Entries.IsEmpty()) Body += TEXT("Одоогоор баримт олдоогүй байна.\n");
    for (int32 i = 0; i < Entries.Num(); ++i) {
        Body += FString::Printf(TEXT("%02d  %s\n\n"), i + 1, *Entries[i].ToString());
    }
    Body += TEXT("\nJ — ХААХ");
    JournalText->SetText(FText::FromString(Body));
}