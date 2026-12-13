#include "Audio/SuuderAmbientDirector.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "Sound/SoundWaveProcedural.h"
#include "GameFramework/Pawn.h"
#include "TimerManager.h"
#include "Engine/World.h"

ASuuderAmbientDirector::ASuuderAmbientDirector() { PrimaryActorTick.bCanEverTick = false; }

void ASuuderAmbientDirector::BeginPlay() {
    Super::BeginPlay();
    GetWorldTimerManager().SetTimer(EventTimer, this, &ASuuderAmbientDirector::PlayNextEvent,
        FMath::FRandRange(MinimumDelay, MaximumDelay), false);
}

void ASuuderAmbientDirector::PlayNextEvent() {
    if (!GetWorld()) return;
    APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
    if (!Player) return;

    const FVector Offset(FMath::FRandRange(-1100.0f, 1100.0f), FMath::FRandRange(-1100.0f, 1100.0f), 0.0f);
    const FVector SoundLocation = Player->GetActorLocation() + Offset;

    if (!AmbientEvents.IsEmpty()) {
        const int32 Index = FMath::RandRange(0, AmbientEvents.Num() - 1);
        if (AmbientEvents[Index]) {
            UGameplayStatics::PlaySoundAtLocation(this, AmbientEvents[Index], SoundLocation,
                FRotator::ZeroRotator, 0.65f, FMath::FRandRange(0.82f, 1.08f));
        }
    } else {
        // Fallback procedural wind: a short, low, modulated rumble with restrained noise.
        constexpr int32 SampleRate = 22050;
        constexpr float Duration = 2.8f;
        const int32 SampleCount = FMath::TruncToInt(SampleRate * Duration);
        USoundWaveProcedural* Wind = NewObject<USoundWaveProcedural>(this);
        if (Wind) {
            Wind->SetSampleRate(SampleRate);
            Wind->NumChannels = 1;
            Wind->Duration = Duration;
            TArray<int16> Samples;
            Samples.SetNumUninitialized(SampleCount);
            const float Phase = FMath::FRandRange(0.0f, 6.28318f);
            for (int32 i = 0; i < SampleCount; ++i) {
                const float Time = static_cast<float>(i) / SampleRate;
                const float Envelope = FMath::Min(1.0f, Time * 2.5f) * FMath::Min(1.0f, (Duration - Time) * 1.5f);
                const float Modulation = 0.65f + 0.35f * FMath::Sin(Time * 1.7f + Phase);
                const float LowTone = FMath::Sin(Time * 2.0f * PI * 48.0f + Phase) * 0.20f;
                const float Undertone = FMath::Sin(Time * 2.0f * PI * 71.0f) * 0.07f;
                const float Noise = FMath::FRandRange(-1.0f, 1.0f) * 0.035f;
                const float Value = FMath::Clamp((LowTone + Undertone + Noise) * Modulation * Envelope, -0.8f, 0.8f);
                Samples[i] = static_cast<int16>(Value * 32767.0f);
            }
            Wind->QueueAudio(reinterpret_cast<const uint8*>(Samples.GetData()), Samples.Num() * sizeof(int16));
            UGameplayStatics::PlaySoundAtLocation(this, Wind, SoundLocation,
                FRotator::ZeroRotator, 0.42f, FMath::FRandRange(0.88f, 1.04f));
        }
    }

    Player->MakeNoise(HearingNoiseLoudness, Player, SoundLocation);
    GetWorldTimerManager().SetTimer(EventTimer, this, &ASuuderAmbientDirector::PlayNextEvent,
        FMath::FRandRange(MinimumDelay, MaximumDelay), false);
}