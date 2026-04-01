// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_Shoot.h"
#include "AIController.h"
#include "CharacterShooter.h"

UBTTask_Shoot::UBTTask_Shoot()
{
    NodeName = "Shoot";
}

EBTNodeResult::Type UBTTask_Shoot::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    Super::ExecuteTask(OwnerComp, NodeMemory);

    if (!OwnerComp.GetAIOwner())
    {
        return EBTNodeResult::Failed;
    }

    ACharacterShooter* Character = Cast<ACharacterShooter>(OwnerComp.GetAIOwner()->GetPawn());

    if (!Character)
    {
        return EBTNodeResult::Failed;
    }
    
    Character->Shoot();

    return EBTNodeResult::Succeeded;
}