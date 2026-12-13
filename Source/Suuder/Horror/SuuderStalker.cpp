#include "Horror/SuuderStalker.h"
#include "Perception/PawnSensingComponent.h"
#include "AIController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "TimerManager.h"
#include "Engine/World.h"

ASuuderStalker::ASuuderStalker() {
    PrimaryActorTick.bCanEverTick = false;
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    AIControllerClass = AAIController::StaticClass();
    GetCharacterMovement()->MaxWalkSpeed = 190.0f;
    Sensing = CreateDefaultSubobject<UPawnSensingComponent>(TEXT("PawnSensing"));
    Sensing->SightRadius = 1500.0f;
    Sensing->SetPeripheralVisionAngle(58.0f);
    Sensing->HearingThreshold = 700.0f;
    Sensing->LOSHearingThreshold = 1100.0f;
    Sensing->bHearNoises = true;
    Sensing->bSeePawns = true;
}

void ASuuderStalker::BeginPlay() {
    Super::BeginPlay();
    Sensing->OnSeePawn.AddDynamic(this, &ASuuderStalker::OnSeePlayer);
    Sensing->OnHearNoise.AddDynamic(this, &ASuuderStalker::OnHearPlayer);
}

void ASuuderStalker::OnSeePlayer(APawn* SeenPawn) {
    if (!SeenPawn || SeenPawn == this) return;
    TargetPawn = SeenPawn;
    if (AAIController* AI = Cast<AAIController>(GetController())) {
        AI->MoveToActor(SeenPawn, 110.0f, true, true, true, nullptr, true);
    }
    GetWorldTimerManager().ClearTimer(ForgetTimer);
    GetWorldTimerManager().SetTimer(ForgetTimer, this, &ASuuderStalker::ForgetPlayer,
        FMath::Max(1.0f, LoseInterestAfterSeconds), false);
}

void ASuuderStalker::OnHearPlayer(APawn* HeardPawn, const FVector& Location, float Loudness) {
    if (HeardPawn == this || Loudness < 0.15f) return;
    if (AAIController* AI = Cast<AAIController>(GetController())) {
        AI->MoveToLocation(Location, 90.0f, true, true, true, false, nullptr, true);
    }
    GetWorldTimerManager().ClearTimer(ForgetTimer);
    GetWorldTimerManager().SetTimer(ForgetTimer, this, &ASuuderStalker::ForgetPlayer,
        FMath::Max(1.0f, LoseInterestAfterSeconds), false);
}

void ASuuderStalker::ForgetPlayer() {
    TargetPawn.Reset();
    if (AAIController* AI = Cast<AAIController>(GetController())) AI->StopMovement();
}