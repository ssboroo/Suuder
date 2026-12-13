#include "Interactables/SuuderPickupActor.h"
#include "Player/SuuderCharacter.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "UObject/ConstructorHelpers.h"

ASuuderPickupActor::ASuuderPickupActor() {
    PrimaryActorTick.bCanEverTick = false;
    EvidenceTitle = FText::FromString(TEXT("Unknown evidence"));
    EvidenceText = FText::FromString(TEXT("There is something written here."));

    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PickupMesh"));
    SetRootComponent(Mesh);
    Mesh->SetCollisionProfileName(TEXT("BlockAll"));

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeMesh.Succeeded()) {
        Mesh->SetStaticMesh(CubeMesh.Object);
    }
    Mesh->SetRelativeScale3D(FVector(0.25f, 0.25f, 0.25f));
}

void ASuuderPickupActor::OnSuuderInteract_Implementation(AActor* Interactor) {
    if (bConsumed) return;

    if (PickupType == ESuuderPickupType::Battery) {
        ASuuderCharacter* Player = Cast<ASuuderCharacter>(Interactor);
        if (!Player) return;

        Player->AddBattery(BatteryRestoreSeconds);
        if (GEngine) {
            GEngine->AddOnScreenDebugMessage(-1, 2.5f, FColor::Green, TEXT("Батарей цэнэг нэмэгдлээ"));
        }
        bConsumed = true;
        Destroy();
        return;
    }

    ASuuderCharacter* Player = Cast<ASuuderCharacter>(Interactor);
    if (!Player || EvidenceId.IsNone()) return;

    Player->CollectEvidence(EvidenceId, EvidenceTitle, EvidenceText);
    bConsumed = true;
    Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    SetActorHiddenInGame(true);
    UE_LOG(LogTemp, Log, TEXT("KHAR SUUDER Evidence [%s]: %s"), *EvidenceId.ToString(), *EvidenceTitle.ToString());
}
