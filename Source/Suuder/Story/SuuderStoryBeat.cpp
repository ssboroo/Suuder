#include "Story/SuuderStoryBeat.h"
#include "Player/SuuderCharacter.h"
#include "Components/BoxComponent.h"
#include "Engine/Engine.h"

ASuuderStoryBeat::ASuuderStoryBeat() {
    PrimaryActorTick.bCanEverTick = false;
    Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("StoryTrigger"));
    SetRootComponent(Trigger);
    Trigger->SetBoxExtent(FVector(100.0f, 100.0f, 120.0f));
    Trigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Trigger->SetCollisionResponseToAllChannels(ECR_Ignore);
    Trigger->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
}

void ASuuderStoryBeat::OnSuuderInteract_Implementation(AActor* Interactor) {
    if (bResolved) return;
    if (ASuuderCharacter* Player = Cast<ASuuderCharacter>(Interactor)) {
        if (Player->HasResolvedStoryBeat(BeatId)) {
            bResolved = true;
            return;
        }
        Player->BeginStoryDialogue(this, Speaker, Dialogue, ChoiceOne, ChoiceTwo);
    }
}

void ASuuderStoryBeat::ResolveChoice(ASuuderCharacter* Player, int32 ChoiceIndex) {
    if (bResolved || !Player) return;
    bResolved = true;
    const bool bFirst = ChoiceIndex == 1;
    Player->RecordStoryChoice(BeatId, ChoiceIndex);
    Player->SetCurrentObjective(bFirst ? ObjectiveOne : ObjectiveTwo);
    if (GEngine) {
        GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Silver,
            (bFirst ? ResponseOne : ResponseTwo).ToString());
    }
    Player->EndStoryDialogue();
    SetActorEnableCollision(false);
}