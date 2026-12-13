#include "Horror/SuuderStalker.h"
#include "Perception/PawnSensingComponent.h"
#include "AIController.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"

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

    ShadowBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ShadowBody"));
    ShadowBody->SetupAttachment(GetCapsuleComponent());
    ShadowBody->SetRelativeLocation(FVector(0.0f, 0.0f, -8.0f));
    ShadowBody->SetRelativeScale3D(FVector(0.42f, 0.42f, 1.65f));
    ShadowBody->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    ShadowHead = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ShadowHead"));
    ShadowHead->SetupAttachment(GetCapsuleComponent());
    ShadowHead->SetRelativeLocation(FVector(0.0f, 0.0f, 92.0f));
    ShadowHead->SetRelativeScale3D(FVector(0.32f, 0.32f, 0.32f));
    ShadowHead->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    if (Cylinder.Succeeded()) ShadowBody->SetStaticMesh(Cylinder.Object);
    if (Sphere.Succeeded()) ShadowHead->SetStaticMesh(Sphere.Object);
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