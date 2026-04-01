// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Mover.h"
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ConditionMoverComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class SIMPLESHOOTER_API UConditionMoverComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UConditionMoverComponent();

	UFUNCTION(BlueprintCallable)
	void SetMover(UMover* ConditionMover);

	UFUNCTION(BlueprintCallable)
	void IsCondition(AActor* KilledActor);

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

private:

	UPROPERTY(EditAnywhere)
	TArray<FName> TargetTags;

	UPROPERTY(VisibleAnywhere, Category = "Combat")
	int ConditionKilledCount;

	UPROPERTY(VisibleAnywhere, Category = "Combat")
	int CurrentKilledCount;

	UMover* MoverComponent;

};
