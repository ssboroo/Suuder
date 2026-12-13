#include "Game/SuuderGameMode.h"
#include "Player/SuuderCharacter.h"
ASuuderGameMode::ASuuderGameMode() {
    DefaultPawnClass = ASuuderCharacter::StaticClass();
}
