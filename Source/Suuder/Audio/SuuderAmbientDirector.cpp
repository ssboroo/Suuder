#include "Audio/SuuderAmbientDirector.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "GameFramework/Pawn.h"
#include "TimerManager.h"
#include "Engine/World.h"

ASuuderAmbientDirector::ASuuderAmbientDirector() { PrimaryActorTick.bCanEverTick = false; }

void ASuuderAmbientDirector::BeginPlay() {
    Super::BeginPlay();
    if (AmbientEvents.Num() > 0) {
        GetWorldTimerManager().SetTimer(EventTimer, this, &ASuuderAmbientDirector::PlayNextEvent,
            FMath::FRandRange(MinimumDelay, MaximumDelay), false);
    }
}

void ASuuderAmbientDirector::PlayNextEvent() {
    if (AmbientEvents.IsEmpty() || !GetWorld()) return;
    APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
    if (Player) {
        const int32 Index = FMath::RandRange(0, AmbientEvents.Num() - 1);
        const FVector Offset(FMath::FRandRange(-900.0f, 900.0f), FMath::FRandRange(-900.0f, 900.0f), 0.0f);
        const FVector SoundLocation = Player->GetActorLocation() + Offset;
        UGameplayStatics::PlaySoundAtLocation(this, AmbientEvents[Index], SoundLocation);
        Player->MakeNoise(HearingNoiseLoudness, Player, SoundLocation);
    }
    GetWorldTimerManager().SetTimer(EventTimer, this, &ASuuderAmbientDirector::PlayNextEvent,
        FMath::FRandRange(MinimumDelay, MaximumDelay), false);
}