#include "ZeroCharacter.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"
#include "ZeroCombatComponent.h"

AZeroCharacter::AZeroCharacter()
{
    PrimaryActorTick.bCanEverTick = false;

    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 600.0f, 0.0f);
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
    GetCharacterMovement()->JumpZVelocity = 560.0f;
    GetCharacterMovement()->AirControl = 0.25f;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 390.0f;
    CameraBoom->SocketOffset = FVector(0.0f, 55.0f, 70.0f);
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->bEnableCameraLag = true;
    CameraBoom->CameraLagSpeed = 12.0f;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;

    CombatComponent = CreateDefaultSubobject<UZeroCombatComponent>(TEXT("Combat"));
}

void AZeroCharacter::BeginPlay()
{
    Super::BeginPlay();
    SpawnTransform = GetActorTransform();
    CurrentHealth = MaximumHealth;
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
    OnHealthChanged(CurrentHealth, MaximumHealth);
}

void AZeroCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    check(PlayerInputComponent);

    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AZeroCharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AZeroCharacter::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &APawn::AddControllerYawInput);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &APawn::AddControllerPitchInput);

    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Pressed, this, &AZeroCharacter::StartSprint);
    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Released, this, &AZeroCharacter::StopSprint);
    PlayerInputComponent->BindAction(TEXT("Dodge"), IE_Pressed, this, &AZeroCharacter::Dodge);
    PlayerInputComponent->BindAction(TEXT("Attack"), IE_Pressed, this, &AZeroCharacter::Attack);
    PlayerInputComponent->BindAction(TEXT("SwordAura"), IE_Pressed, this, &AZeroCharacter::SwordAura);
    PlayerInputComponent->BindAction(TEXT("FrostNova"), IE_Pressed, this, &AZeroCharacter::FrostNova);
    PlayerInputComponent->BindAction(TEXT("Meteor"), IE_Pressed, this, &AZeroCharacter::Meteor);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Released, this, &ACharacter::StopJumping);
}

void AZeroCharacter::MoveForward(float Value)
{
    if (Controller && !FMath::IsNearlyZero(Value))
    {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Value);
    }
}

void AZeroCharacter::MoveRight(float Value)
{
    if (Controller && !FMath::IsNearlyZero(Value))
    {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Value);
    }
}

void AZeroCharacter::StartSprint()
{
    GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
}

void AZeroCharacter::StopSprint()
{
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void AZeroCharacter::Dodge()
{
    const float Now = GetWorld()->GetTimeSeconds();
    if (Now - LastDodgeTime < DodgeCooldown)
    {
        return;
    }

    LastDodgeTime = Now;
    const FVector Direction = GetLastMovementInputVector().IsNearlyZero()
        ? GetActorForwardVector()
        : GetLastMovementInputVector().GetSafeNormal();
    LaunchCharacter(Direction * 900.0f + FVector(0.0f, 0.0f, 90.0f), true, false);
    CombatComponent->NotifyAction(TEXT("Dodge"), GetActorLocation());
}

void AZeroCharacter::Attack()
{
    CombatComponent->Attack();
}

void AZeroCharacter::SwordAura()
{
    CombatComponent->UseSwordAura();
}

void AZeroCharacter::FrostNova()
{
    CombatComponent->UseFrostNova();
}

void AZeroCharacter::Meteor()
{
    CombatComponent->UseMeteor();
}

float AZeroCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
    AController* EventInstigator, AActor* DamageCauser)
{
    const float AppliedDamage = Super::TakeDamage(
        DamageAmount, DamageEvent, EventInstigator, DamageCauser);
    CurrentHealth = FMath::Clamp(CurrentHealth - AppliedDamage, 0.0f, MaximumHealth);
    OnHealthChanged(CurrentHealth, MaximumHealth);

    if (CurrentHealth <= 0.0f)
    {
        OnPlayerDefeated();
        CurrentHealth = MaximumHealth;
        SetActorTransform(SpawnTransform);
        OnHealthChanged(CurrentHealth, MaximumHealth);
    }

    return AppliedDamage;
}

float AZeroCharacter::GetHealthPercent() const
{
    return MaximumHealth > 0.0f ? CurrentHealth / MaximumHealth : 0.0f;
}

void AZeroCharacter::SetDescentLevel(int32 NewLevel)
{
    CombatComponent->SetDescentLevel(NewLevel);
}
