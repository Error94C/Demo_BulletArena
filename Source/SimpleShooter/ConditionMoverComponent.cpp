// Fill out your copyright notice in the Description page of Project Settings.


#include "ConditionMoverComponent.h"
#include "Kismet/GameplayStatics.h"

// Sets default values for this component's properties
UConditionMoverComponent::UConditionMoverComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
}


// Called when the game starts
void UConditionMoverComponent::BeginPlay()
{
	Super::BeginPlay();

	ConditionKilledCount = 0;
	CurrentKilledCount = 0;

	for (FName Tag : TargetTags)
    {
        TArray<AActor*> ActorsWithTag;
        UGameplayStatics::GetAllActorsWithTag(GetWorld(), Tag, ActorsWithTag);
        ConditionKilledCount += ActorsWithTag.Num();
    }
}

void UConditionMoverComponent::SetMover(UMover* ConditionMover)
{
	MoverComponent = ConditionMover;
}

void UConditionMoverComponent::IsCondition(AActor* KilledPawn)
{
	if (!KilledPawn || !MoverComponent) return;

	for (FName Tag : TargetTags)
	{
		if (KilledPawn->ActorHasTag(Tag))
		{
			CurrentKilledCount++;
			break;
		}
	}

	if (CurrentKilledCount >= ConditionKilledCount)
	{
		MoverComponent->SetShouldMove(true);
	}
}

