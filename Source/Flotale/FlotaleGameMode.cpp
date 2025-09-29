// Copyright Epic Games, Inc. All Rights Reserved.

#include "FlotaleGameMode.h"
#include "FlotaleCharacter.h"
#include "UObject/ConstructorHelpers.h"

AFlotaleGameMode::AFlotaleGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
