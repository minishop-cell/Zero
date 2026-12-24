#include "ZeroEnemyCharacter.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"

AZeroEnemyCharacter::AZeroEnemyCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    GetCharacterMovement()->MaxWalkSpeed = 260.0f;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 480.0f, 0.0f);
    bUseControllerRotationYaw = false;
}

void AZeroEnemyCharacter::BeginPlay()
{
    Super::BeginPlay();
    CurrentHealth = MaximumHealth;
}

void AZeroEnemyCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
    if (!Player)
    {
        return;
    }

    const FVector ToPlayer = Player->GetActorLocation() - GetActorLocation();
    const float Distance = ToPlayer.Size2D();
    if (Distance > DetectionRange)
    {
        return;
    }

    if (Distance > 170.0f)
    {
        AddMovementInput(ToPlayer.GetSafeNormal2D(), 1.0f, true);
        return;
    }

    const float Now = GetWorld()->GetTimeSeconds();
    if (Now >= NextAttackTime)
    {
        NextAttackTime = Now + 1.7f;
        UGameplayStatics::ApplyDamage(
            Player, AttackDamage, GetController(), this, nullptr);
    }
}

float AZeroEnemyCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
    AController* EventInstigator, AActor* DamageCauser)
{
    const float AppliedDamage = Super::TakeDamage(
        DamageAmount, DamageEvent, EventInstigator, DamageCauser);
    CurrentHealth = FMath::Max(0.0f, CurrentHealth - AppliedDamage);
    if (CurrentHealth <= 0.0f)
    {
        OnEnemyDefeated();
        Destroy();
    }

    return AppliedDamage;
}
