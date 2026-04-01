// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterShooter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Gun.h"
#include "Kismet/GameplayStatics.h"
#include "ConditionMoverComponent.h"
#include "Components/CapsuleComponent.h"
#include "ShooterGameMode.h"

// Sets default values
ACharacterShooter::ACharacterShooter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring Arm"));
    SpringArm->SetupAttachment(RootComponent);

    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    Camera->SetupAttachment(SpringArm);
}

// Called when the game starts or when spawned
void ACharacterShooter::BeginPlay()
{
	Super::BeginPlay();

	Health = MaxHealth;

	Gun = GetWorld()->SpawnActor<AGun>(GunClass);
	GetMesh()->HideBoneByName(TEXT("weapon_r"), EPhysBodyOp::PBO_None);
	Gun->AttachToComponent(GetMesh(), FAttachmentTransformRules::KeepRelativeTransform, TEXT("WeaponSocket"));
	Gun->SetOwner(this);
	
}

// Called every frame
void ACharacterShooter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void ACharacterShooter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &ACharacterShooter::MoveForward);
	PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &ACharacterShooter::MoveRight);
	PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &ACharacterShooter::LookUp);
	PlayerInputComponent->BindAxis(TEXT("LookRight"), this, &ACharacterShooter::LookRight);
	PlayerInputComponent->BindAction(TEXT("Jump"), EInputEvent::IE_Pressed, this, &ACharacter::Jump);
	PlayerInputComponent->BindAction(TEXT("Shoot"), EInputEvent::IE_Pressed, this, &ACharacterShooter::Shoot);
}

float ACharacterShooter::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser)
{
	float DamageToApply = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	DamageToApply = FMath::Min(Health, DamageToApply);
	Health -= DamageToApply;
	// UE_LOG(LogTemp, Warning, TEXT("HP left: %f"), Health);

	if (IsDead())
	{
		AShooterGameMode* GameMode = GetWorld()->GetAuthGameMode<AShooterGameMode>();

		if (GameMode)
		{
			GameMode->PawnKilled(this);
		}

		OnDeathProcessed();
		DetachFromControllerPendingDestroy();
		GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}

	return DamageToApply;
}

bool ACharacterShooter::IsDead() const
{
	return Health <=0;
}

float ACharacterShooter::GetHealthPercent() const
{
	return Health / MaxHealth;
}

int ACharacterShooter::GetEnemyCount(TSubclassOf<AActor> EnemyClass) const
{
	UWorld* World = GetWorld();
    if (!EnemyClass) {return 0;}
    if (!World) {return 0;}

    TArray<AActor*> EnemyActors;
    UGameplayStatics::GetAllActorsOfClass(World, EnemyClass, EnemyActors);

    int AliveEnemyCount = 0;
    for (AActor* Ene : EnemyActors)
    {
        ACharacterShooter* EneShooter = Cast<ACharacterShooter>(Ene);
        if (EneShooter && !EneShooter->IsDead())
        {
            AliveEnemyCount++;
        }
    }
    return AliveEnemyCount;
}

void ACharacterShooter::MoveForward(float AxisValue)
{
	AddMovementInput(GetActorForwardVector() * AxisValue);
}

void ACharacterShooter::MoveRight(float AxisValue)
{
	AddMovementInput(GetActorRightVector() * AxisValue);
}

void ACharacterShooter::LookUp(float AxisValue)
{
	AddControllerPitchInput(AxisValue);
}

void ACharacterShooter::LookRight(float AxisValue)
{
	AddControllerYawInput(AxisValue);
}

void ACharacterShooter::Shoot()
{
	Gun->PullTrigger();
}
