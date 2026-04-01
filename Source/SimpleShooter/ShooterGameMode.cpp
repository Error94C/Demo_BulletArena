// Fill out your copyright notice in the Description page of Project Settings.


#include "ShooterGameMode.h"
#include "CharacterShooter.h"
#include "EngineUtils.h"

void AShooterGameMode::PawnKilled(APawn* PawnKilled)
{
    if (PawnKilled == nullptr || PawnKilled->IsPlayerControlled())
    {
        return;
    }

    for (ACharacterShooter* Character : TActorRange<ACharacterShooter>(GetWorld()))
    {
        if (Character != nullptr && !Character->IsPlayerControlled() && !Character->IsDead())
        {
            return;
        }
    }

    if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
    {
        PlayerController->GameHasEnded(nullptr, true);
    }
}
