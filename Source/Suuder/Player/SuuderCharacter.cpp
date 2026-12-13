#include "Player/SuuderCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SpotLightComponent.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Interaction/SuuderInteractable.h"
#include "Kismet/GameplayStatics.h"
#include "Save/SuuderSaveGame.h"\n#include "UI/SuuderHUDWidget.h"\n#include "Blueprint/UserWidget.h"

namespace {
    const TCHAR* SuuderSaveSlot = TEXT("KHARSUUDER_SAVE");
    constexpr int32 SuuderSaveUserIndex = 0;
}

ASuuderCharacter::ASuuderCharacter() {
    PrimaryActorTick.bCanEverTick = true;
    GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);
    GetCharacterMovement()->MaxWalkSpeed = 260.0f;
    GetCharacterMovement()->BrakingDecelerationWalking = 1400.0f;

    FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
    FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
    FirstPersonCamera->SetRelativeLocation(FVector(0.0f, 0.0f, 64.0f));
    FirstPersonCamera->bUsePawnControlRotation = true;
    FirstPersonCamera->FieldOfView = 90.0f;

    Flashlight = CreateDefaultSubobject<USpotLightComponent>(TEXT("Flashlight"));
    Flashlight->SetupAttachment(FirstPersonCamera);
    Flashlight->SetRelativeLocation(FVector(28.0f, 8.0f, -8.0f));
    Flashlight->SetIntensity(8500.0f);
    Flashlight->SetAttenuationRadius(2200.0f);
    Flashlight->SetInnerConeAngle(18.0f);
    Flashlight->SetOuterConeAngle(32.0f);
    Flashlight->SetVisibility(false);
}
void ASuuderCharacter::BeginPlay() {
    Super::BeginPlay();
    BatterySeconds = MaxBatterySeconds;\n    if (APlayerController* PC = Cast<APlayerController>(GetController())) {\n        HUDWidget = CreateWidget<USuuderHUDWidget>(PC, USuuderHUDWidget::StaticClass());\n        if (HUDWidget) HUDWidget->AddToViewport(20);\n    }
}
void ASuuderCharacter::Tick(float DeltaSeconds) {
    Super::Tick(DeltaSeconds);
    if (bFlashlightOn) {
        BatterySeconds = FMath::Max(0.0f, BatterySeconds - DeltaSeconds);
        if (BatterySeconds <= 0.0f) {
            bFlashlightOn = false;
            Flashlight->SetVisibility(false);
        }
    }
}
void ASuuderCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) {
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &ASuuderCharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &ASuuderCharacter::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &APawn::AddControllerYawInput);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &APawn::AddControllerPitchInput);
    PlayerInputComponent->BindAction(TEXT("ToggleFlashlight"), IE_Pressed, this, &ASuuderCharacter::ToggleFlashlight);
    PlayerInputComponent->BindAction(TEXT("Interact"), IE_Pressed, this, &ASuuderCharacter::Interact);
    PlayerInputComponent->BindAction(TEXT("OpenJournal"), IE_Pressed, this, &ASuuderCharacter::ShowJournal);
    PlayerInputComponent->BindAction(TEXT("SaveProgress"), IE_Pressed, this, &ASuuderCharacter::SaveProgress);
    PlayerInputComponent->BindAction(TEXT("LoadProgress"), IE_Pressed, this, &ASuuderCharacter::LoadProgress);
}
void ASuuderCharacter::MoveForward(float Value) {
    if (Controller && FMath::Abs(Value) > KINDA_SMALL_NUMBER) AddMovementInput(GetActorForwardVector(), Value);
}
void ASuuderCharacter::MoveRight(float Value) {
    if (Controller && FMath::Abs(Value) > KINDA_SMALL_NUMBER) AddMovementInput(GetActorRightVector(), Value);
}
void ASuuderCharacter::ToggleFlashlight() {
    if (BatterySeconds <= 0.0f) return;
    bFlashlightOn = !bFlashlightOn;
    Flashlight->SetVisibility(bFlashlightOn);
}
void ASuuderCharacter::Interact() {
    if (!FirstPersonCamera || !GetWorld()) return;
    const FVector Start = FirstPersonCamera->GetComponentLocation();
    const FVector End = Start + FirstPersonCamera->GetForwardVector() * InteractionDistance;
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(SuuderInteract), false, this);
    if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params)) {
        if (AActor* HitActor = Hit.GetActor(); HitActor && HitActor->GetClass()->ImplementsInterface(USuuderInteractable::StaticClass())) {
            ISuuderInteractable::Execute_OnSuuderInteract(HitActor, this);
        }
    }
}
void ASuuderCharacter::ShowJournal() {
    if (HUDWidget) {
        HUDWidget->ToggleJournal();
        return;
    }
    if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Silver, TEXT("Тэмдэглэлийн дэвтэр ачаалагдаагүй байна"));
}include "Player/SuuderCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SpotLightComponent.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Interaction/SuuderInteractable.h"
#include "Kismet/GameplayStatics.h"
#include "Save/SuuderSaveGame.h"\n#include "UI/SuuderHUDWidget.h"\n#include "Blueprint/UserWidget.h"

namespace {
    const TCHAR* SuuderSaveSlot = TEXT("KHARSUUDER_SAVE");
    constexpr int32 SuuderSaveUserIndex = 0;
}

ASuuderCharacter::ASuuderCharacter() {
    PrimaryActorTick.bCanEverTick = true;
    GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);
    GetCharacterMovement()->MaxWalkSpeed = 260.0f;
    GetCharacterMovement()->BrakingDecelerationWalking = 1400.0f;

    FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
    FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
    FirstPersonCamera->SetRelativeLocation(FVector(0.0f, 0.0f, 64.0f));
    FirstPersonCamera->bUsePawnControlRotation = true;
    FirstPersonCamera->FieldOfView = 90.0f;

    Flashlight = CreateDefaultSubobject<USpotLightComponent>(TEXT("Flashlight"));
    Flashlight->SetupAttachment(FirstPersonCamera);
    Flashlight->SetRelativeLocation(FVector(28.0f, 8.0f, -8.0f));
    Flashlight->SetIntensity(8500.0f);
    Flashlight->SetAttenuationRadius(2200.0f);
    Flashlight->SetInnerConeAngle(18.0f);
    Flashlight->SetOuterConeAngle(32.0f);
    Flashlight->SetVisibility(false);
}
void ASuuderCharacter::BeginPlay() {
    Super::BeginPlay();
    BatterySeconds = MaxBatterySeconds;\n    if (APlayerController* PC = Cast<APlayerController>(GetController())) {\n        HUDWidget = CreateWidget<USuuderHUDWidget>(PC, USuuderHUDWidget::StaticClass());\n        if (HUDWidget) HUDWidget->AddToViewport(20);\n    }
}
void ASuuderCharacter::Tick(float DeltaSeconds) {
    Super::Tick(DeltaSeconds);
    if (bFlashlightOn) {
        BatterySeconds = FMath::Max(0.0f, BatterySeconds - DeltaSeconds);
        if (BatterySeconds <= 0.0f) {
            bFlashlightOn = false;
            Flashlight->SetVisibility(false);
        }
    }
}
void ASuuderCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) {
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &ASuuderCharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &ASuuderCharacter::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &APawn::AddControllerYawInput);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &APawn::AddControllerPitchInput);
    PlayerInputComponent->BindAction(TEXT("ToggleFlashlight"), IE_Pressed, this, &ASuuderCharacter::ToggleFlashlight);
    PlayerInputComponent->BindAction(TEXT("Interact"), IE_Pressed, this, &ASuuderCharacter::Interact);
    PlayerInputComponent->BindAction(TEXT("OpenJournal"), IE_Pressed, this, &ASuuderCharacter::ShowJournal);
    PlayerInputComponent->BindAction(TEXT("SaveProgress"), IE_Pressed, this, &ASuuderCharacter::SaveProgress);
    PlayerInputComponent->BindAction(TEXT("LoadProgress"), IE_Pressed, this, &ASuuderCharacter::LoadProgress);
}
void ASuuderCharacter::MoveForward(float Value) {
    if (Controller && FMath::Abs(Value) > KINDA_SMALL_NUMBER) AddMovementInput(GetActorForwardVector(), Value);
}
void ASuuderCharacter::MoveRight(float Value) {
    if (Controller && FMath::Abs(Value) > KINDA_SMALL_NUMBER) AddMovementInput(GetActorRightVector(), Value);
}
void ASuuderCharacter::ToggleFlashlight() {
    if (BatterySeconds <= 0.0f) return;
    bFlashlightOn = !bFlashlightOn;
    Flashlight->SetVisibility(bFlashlightOn);
}
void ASuuderCharacter::Interact() {
    if (!FirstPersonCamera || !GetWorld()) return;
    const FVector Start = FirstPersonCamera->GetComponentLocation();
    const FVector End = Start + FirstPersonCamera->GetForwardVector() * InteractionDistance;
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(SuuderInteract), false, this);
    if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params)) {
        if (AActor* HitActor = Hit.GetActor(); HitActor && HitActor->GetClass()->ImplementsInterface(USuuderInteractable::StaticClass())) {
            ISuuderInteractable::Execute_OnSuuderInteract(HitActor, this);
        }
    }
}
void ASuuderCharacter::ShowJournal() {
    if (GEngine) {
        if (EvidenceJournalEntries.IsEmpty()) {
            GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Silver, TEXT("Тэмдэглэлийн дэвтэр хоосон байна"));
            return;
        }
        GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Cyan, TEXT("ОЛДСОН НОТЛОХ БАРИМТ"));
        for (int32 Index = 0; Index < EvidenceJournalEntries.Num(); ++Index) {
            GEngine->AddOnScreenDebugMessage(-1, 8.0f, FColor::White,
                FString::Printf(TEXT("%02d. %s"), Index + 1, *EvidenceJournalEntries[Index].ToString()));
        }
    }
}

void ASuuderCharacter::CollectEvidence(FName EvidenceId, const FText& Title, const FText& Description) {
    if (EvidenceId.IsNone() || CollectedEvidenceIds.Contains(EvidenceId)) return;
    CollectedEvidenceIds.Add(EvidenceId);
    EvidenceJournalEntries.Add(FText::Format(
        FText::FromString(TEXT("{0}: {1}")),
        Title,
        Description
    ));
    if (GEngine) {
        GEngine->AddOnScreenDebugMessage(-1, 4.0f, FColor::Cyan,
            FText::Format(FText::FromString(TEXT("Тэмдэглэлд нэмэгдлээ: {0}")), Title).ToString());
    }
}

void ASuuderCharacter::SaveProgress() {
    USuuderSaveGame* SaveData = Cast<USuuderSaveGame>(
        UGameplayStatics::CreateSaveGameObject(USuuderSaveGame::StaticClass())
    );
    if (!SaveData) return;

    SaveData->PlayerTransform = GetActorTransform();
    SaveData->BatterySeconds = BatterySeconds;
    SaveData->bFlashlightOn = bFlashlightOn;
    SaveData->CollectedEvidenceIds = CollectedEvidenceIds;
    SaveData->EvidenceJournalEntries = EvidenceJournalEntries;

    if (UGameplayStatics::SaveGameToSlot(SaveData, SuuderSaveSlot, SuuderSaveUserIndex)) {
        if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, TEXT("Тоглоом хадгалагдлаа"));
    }
}
void ASuuderCharacter::LoadProgress() {
    if (!UGameplayStatics::DoesSaveGameExist(SuuderSaveSlot, SuuderSaveUserIndex)) {
        if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, TEXT("Хадгалсан тоглоом олдсонгүй"));
        return;
    }

    USuuderSaveGame* SaveData = Cast<USuuderSaveGame>(
        UGameplayStatics::LoadGameFromSlot(SuuderSaveSlot, SuuderSaveUserIndex)
    );
    if (!SaveData) return;

    SetActorTransform(SaveData->PlayerTransform, false, nullptr, ETeleportType::TeleportPhysics);
    BatterySeconds = FMath::Clamp(SaveData->BatterySeconds, 0.0f, MaxBatterySeconds);
    bFlashlightOn = SaveData->bFlashlightOn && BatterySeconds > 0.0f;
    CollectedEvidenceIds = SaveData->CollectedEvidenceIds;
    EvidenceJournalEntries = SaveData->EvidenceJournalEntries;
    Flashlight->SetVisibility(bFlashlightOn);
    if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, TEXT("Тоглоом ачааллаа"));
}
float ASuuderCharacter::GetBatteryFraction() const {
    return MaxBatterySeconds > 0.0f ? FMath::Clamp(BatterySeconds / MaxBatterySeconds, 0.0f, 1.0f) : 0.0f;
}
void ASuuderCharacter::AddBattery(float Seconds) {
    BatterySeconds = FMath::Clamp(BatterySeconds + FMath::Max(0.0f, Seconds), 0.0f, MaxBatterySeconds);
}
