// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CharacterShooter.generated.h"

UCLASS()
class SIMPLESHOOTER_API ACharacterShooter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ACharacterShooter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual float TakeDamage(
		float DamageAmount,
		struct FDamageEvent const& DamageEvent,
		class AController* EventInstigator,
		AActor* DamageCauser
	) override;

	void Shoot();

	UFUNCTION(BluePrintCallable)
	bool IsDead() const;

	UFUNCTION(BluePrintCallable)
	float GetHealthPercent() const;

	UFUNCTION(BlueprintImplementableEvent, Category="Combat")
	void OnDeathProcessed();
	
	UFUNCTION(BlueprintCallable, Category="Combat")
    int GetEnemyCount(TSubclassOf<AActor> EnemyClass) const;

private:

	void MoveForward(float AxisValue);
	void MoveRight(float AxisValue);
	void LookUp(float AxisValue);
	void LookRight(float AxisValue);

	UPROPERTY(VisibleAnywhere, Category = "Components")
	class USpringArmComponent* SpringArm;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	class UCameraComponent* Camera;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<class AGun> GunClass;

	UPROPERTY(EditDefaultsOnly)
	class AGun* Gun;

	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	float MaxHealth = 100.f;

	UPROPERTY(VisibleAnywhere, Category = "Combat")
	float Health = 0.f;

};
