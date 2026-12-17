#include "SilicateGameModeBase.h"
#include "Player/SilicateCharacter.h"

ASilicateGameModeBase::ASilicateGameModeBase()
{
	DefaultPawnClass = ASilicateCharacter::StaticClass();
}
