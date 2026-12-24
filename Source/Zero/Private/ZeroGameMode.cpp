#include "ZeroGameMode.h"
#include "ZeroCharacter.h"

AZeroGameMode::AZeroGameMode()
{
    DefaultPawnClass = AZeroCharacter::StaticClass();
}
