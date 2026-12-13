#include "Horror/SuuderShadowEvent.h"
#include "Player/SuuderCharacter.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"

ASuuderShadowEvent::ASuuderShadowEvent() {
    PrimaryActorTick.bCanEverTick = false;

    Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
    SetRootComponent(Trigger);
    Trigger->SetBoxExtent(FVector(240.0f, 240.0f, 150.0f));
    Trigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Trigger->SetCollisionObjectType(ECC_WorldDynamic);
    Trigger->SetCollisionResponseToAllChannels(ECR_Ignore);
    Trigger->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

    Apparition = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Apparition"));
    Apparition->SetupAttachment(Trigger);
    Apparition->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Apparition->SetRelativeLocation(FVector(360.0f, 0.0f, 0.0f));
    Apparition->SetRelativeScale3D(FVector(0.22f, 0.22f, 1.8f));
    Apparition->SetHiddenInGame(true);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> ShadowMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    if (ShadowMesh.Succeeded()) {
        Apparition->SetStaticMesh(ShadowMesh.Object);
    }
}

void ASuuderShadowEvent::BeginPlay() {
    Super::BeginPlay();
    Trigger->OnComponentBeginOverlap.AddDynamic(this, &ASuuderShadowEvent::OnTriggerBeginOverlap);
}

void ASuuderShadowEvent::OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex,
    bool bFromSweep, const FHitResult& SweepResult) {
    if (bHasTriggered || !OtherActor || !OtherActor->IsA(ASuuderCharacter::StaticClass())) return;

    bHasTriggered = true;
    Apparition->SetHiddenInGame(false);
    Apparition->SetWorldRotation((OtherActor->GetActorLocation() - Apparition->GetComponentLocation()).Rotation());

    if (GetWorld()) {
        GetWorldTimerManager().SetTimer(RevealTimer, this, &ASuuderShadowEvent::Conceal,
            FMath::Max(0.1f, RevealDuration), false);
    }
}

void ASuuderShadowEvent::Conceal() {
    Apparition->SetHiddenInGame(true);
    if (bDestroyAfterReveal) {
        Destroy();
    } else {
        Trigger->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }
}
