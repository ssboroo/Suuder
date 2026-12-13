#include "Player/SuuderCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SpotLightComponent.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Interaction/SuuderInteractable.h"
#include "Kismet/GameplayStatics.h"
#include "Save/SuuderSaveGame.h"
#include "UI/SuuderHUDWidget.h"
#include "Blueprint/UserWidget.h"
#include "Story/SuuderStoryBeat.h"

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
    BatterySeconds = MaxBatterySeconds;
    InitializeHUD();
}

void ASuuderCharacter::PossessedBy(AController* NewController) {
    Super::PossessedBy(NewController);
    InitializeHUD();
}

void ASuuderCharacter::OnRep_Controller() {
    Super::OnRep_Controller();
    InitializeHUD();
}

void ASuuderCharacter::InitializeHUD() {
    if (HUDWidget || !IsLocallyControlled()) return;
    APlayerController* PC = Cast<APlayerController>(GetController());
    if (!PC || !PC->IsLocalController()) return;
    HUDWidget = CreateWidget<USuuderHUDWidget>(PC, USuuderHUDWidget::StaticClass());
    if (HUDWidget) {
        HUDWidget->AddToViewport(20);
        HUDWidget->SetObjective(CurrentObjective);
    }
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
    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Pressed, this, &ASuuderCharacter::StartSprint);
    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Released, this, &ASuuderCharacter::StopSprint);
    PlayerInputComponent->BindAction(TEXT("Interact"), IE_Pressed, this, &ASuuderCharacter::Interact);
    PlayerInputComponent->BindAction(TEXT("OpenJournal"), IE_Pressed, this, &ASuuderCharacter::ShowJournal);
    PlayerInputComponent->BindAction(TEXT("StoryChoiceOne"), IE_Pressed, this, &ASuuderCharacter::ChooseStoryOptionOne);
    PlayerInputComponent->BindAction(TEXT("StoryChoiceTwo"), IE_Pressed, this, &ASuuderCharacter::ChooseStoryOptionTwo);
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
    if (HUDWidget) HUDWidget->ToggleJournal();
}
void ASuuderCharacter::BeginStoryDialogue(ASuuderStoryBeat* Beat, const FText& Speaker, const FText& Dialogue, const FText& ChoiceOne, const FText& ChoiceTwo) {
    if (!Beat || !HUDWidget || ActiveStoryBeat.IsValid()) return;
    ActiveStoryBeat = Beat;
    HUDWidget->ShowDialogue(Speaker, Dialogue, ChoiceOne, ChoiceTwo);
}
void ASuuderCharacter::EndStoryDialogue() {
    ActiveStoryBeat.Reset();
    if (HUDWidget) HUDWidget->HideDialogue();
}
void ASuuderCharacter::RecordStoryChoice(FName BeatId, int32 ChoiceIndex) {
    if (BeatId.IsNone() || ResolvedStoryBeatIds.Contains(BeatId)) return;
    ResolvedStoryBeatIds.Add(BeatId);
    StoryChoices.Add(ChoiceIndex);
}
void ASuuderCharacter::SetCurrentObjective(const FText& Objective) {
    CurrentObjective = Objective;
    if (HUDWidget) HUDWidget->SetObjective(Objective);
}
void ASuuderCharacter::ChooseStoryOptionOne() {
    if (ActiveStoryBeat.IsValid()) ActiveStoryBeat->ResolveChoice(this, 1);
}
void ASuuderCharacter::ChooseStoryOptionTwo() {
    if (ActiveStoryBeat.IsValid()) ActiveStoryBeat->ResolveChoice(this, 2);
}

void ASuuderCharacter::CollectEvidence(FName EvidenceId, const FText& Title, const FText& Description) {
    if (EvidenceId.IsNone() || CollectedEvidenceIds.Contains(EvidenceId)) return;
    CollectedEvidenceIds.Add(EvidenceId);
    EvidenceJournalEntries.Add(FText::Format(FText::FromString(TEXT("{0}: {1}")), Title, Description));
    if (EvidenceId == FName(TEXT("CH01_FAMILY_PHOTOGRAPH"))) {
        SetCurrentObjective(FText::FromString(TEXT("Гэрийн гаднах мөрийг шалга.")));
    }
    if (GEngine) {
        GEngine->AddOnScreenDebugMessage(-1, 4.0f, FColor::Cyan,
            FText::Format(FText::FromString(TEXT("Тэмдэглэлд нэмэгдлээ: {0}")), Title).ToString());
    }
}
void ASuuderCharacter::SaveProgress() {
    USuuderSaveGame* SaveData = Cast<USuuderSaveGame>(UGameplayStatics::CreateSaveGameObject(USuuderSaveGame::StaticClass()));
    if (!SaveData) return;
    SaveData->PlayerTransform = GetActorTransform();
    SaveData->BatterySeconds = BatterySeconds;
    SaveData->bFlashlightOn = bFlashlightOn;
    SaveData->CollectedEvidenceIds = CollectedEvidenceIds;
    SaveData->EvidenceJournalEntries = EvidenceJournalEntries;
    SaveData->ResolvedStoryBeatIds = ResolvedStoryBeatIds;
    SaveData->StoryChoices = StoryChoices;
    SaveData->CurrentObjective = CurrentObjective;
    if (UGameplayStatics::SaveGameToSlot(SaveData, SuuderSaveSlot, SuuderSaveUserIndex) && GEngine) {
        GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, TEXT("Тоглоом хадгалагдлаа"));
    }
}
void ASuuderCharacter::LoadProgress() {
    if (!UGameplayStatics::DoesSaveGameExist(SuuderSaveSlot, SuuderSaveUserIndex)) {
        if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, TEXT("Хадгалсан тоглоом олдсонгүй"));
        return;
    }
    USuuderSaveGame* SaveData = Cast<USuuderSaveGame>(UGameplayStatics::LoadGameFromSlot(SuuderSaveSlot, SuuderSaveUserIndex));
    if (!SaveData) return;
    SetActorTransform(SaveData->PlayerTransform, false, nullptr, ETeleportType::TeleportPhysics);
    BatterySeconds = FMath::Clamp(SaveData->BatterySeconds, 0.0f, MaxBatterySeconds);
    bFlashlightOn = SaveData->bFlashlightOn && BatterySeconds > 0.0f;
    CollectedEvidenceIds = SaveData->CollectedEvidenceIds;
    EvidenceJournalEntries = SaveData->EvidenceJournalEntries;
    ResolvedStoryBeatIds = SaveData->ResolvedStoryBeatIds;
    StoryChoices = SaveData->StoryChoices;
    CurrentObjective = SaveData->CurrentObjective;
    if (HUDWidget) HUDWidget->SetObjective(CurrentObjective);
    Flashlight->SetVisibility(bFlashlightOn);
    if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, TEXT("Тоглоом ачааллаа"));
}
float ASuuderCharacter::GetBatteryFraction() const {
    return MaxBatterySeconds > 0.0f ? FMath::Clamp(BatterySeconds / MaxBatterySeconds, 0.0f, 1.0f) : 0.0f;
}
void ASuuderCharacter::AddBattery(float Seconds) {
    BatterySeconds = FMath::Clamp(BatterySeconds + FMath::Max(0.0f, Seconds), 0.0f, MaxBatterySeconds);
}
void ASuuderCharacter::StartSprint() {
    GetCharacterMovement()->MaxWalkSpeed = 430.0f;
    GetWorldTimerManager().SetTimer(SprintNoiseTimer, this, &ASuuderCharacter::EmitSprintNoise, 0.72f, true, 0.0f);
}

void ASuuderCharacter::StopSprint() {
    GetCharacterMovement()->MaxWalkSpeed = 260.0f;
    GetWorldTimerManager().ClearTimer(SprintNoiseTimer);
}

void ASuuderCharacter::EmitSprintNoise() {
    if (GetVelocity().Size2D() > 35.0f) {
        MakeNoise(0.85f, this, GetActorLocation());
    }
}
