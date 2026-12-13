#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interaction/SuuderInteractable.h"
#include "SuuderStoryBeat.generated.h"

class UBoxComponent;
class ASuuderCharacter;

UCLASS()
class SUUDER_API ASuuderStoryBeat : public AActor, public ISuuderInteractable {
    GENERATED_BODY()
public:
    ASuuderStoryBeat();
    virtual void OnSuuderInteract_Implementation(AActor* Interactor) override;
    void ResolveChoice(ASuuderCharacter* Player, int32 ChoiceIndex);
protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Suuder|Story")
    TObjectPtr<UBoxComponent> Trigger;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Suuder|Story")
    FName BeatId = TEXT("CH01_GER_OLD_WOMAN");
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Suuder|Story")
    FText Speaker = FText::FromString(TEXT("Үл таних эмэгтэй"));
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Suuder|Story", meta=(MultiLine="true"))
    FText Dialogue = FText::FromString(TEXT("Чи энэ замаар ганцаараа ирээгүй. Ард чинь нэг хүн алхаж байгаа."));
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Suuder|Story")
    FText ChoiceOne = FText::FromString(TEXT("1 — Хэн намайг дагаад байгаа юм бэ?"));
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Suuder|Story")
    FText ChoiceTwo = FText::FromString(TEXT("2 — Би эндээс явах хэрэгтэй."));
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Suuder|Story")
    FText ResponseOne = FText::FromString(TEXT("Тэр чиний мөрийг биш, сүүдрийг чинь дагаж байгаа."));
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Suuder|Story")
    FText ResponseTwo = FText::FromString(TEXT("Явах зам чинь аль хэдийн хаагдсан."));
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Suuder|Story")
    FText ObjectiveOne = FText::FromString(TEXT("Гэрийн доторх хуучин зургийг ол."));
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Suuder|Story")
    FText ObjectiveTwo = FText::FromString(TEXT("Гэрийн гаднах мөрийг шалга."));
    bool bResolved = false;
};