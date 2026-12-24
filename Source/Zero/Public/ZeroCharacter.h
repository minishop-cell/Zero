#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ZeroCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UZeroCombatComponent;

UCLASS()
class ZERO_API AZeroCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AZeroCharacter();

    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
        AController* EventInstigator, AActor* DamageCauser) override;

    UFUNCTION(BlueprintPure, Category = "ZERO|Character")
    float GetHealthPercent() const;

    UFUNCTION(BlueprintCallable, Category = "ZERO|Progression")
    void SetDescentLevel(int32 NewLevel);

    UFUNCTION(BlueprintImplementableEvent, Category = "ZERO|Character")
    void OnHealthChanged(float CurrentHealth, float MaximumHealth);

    UFUNCTION(BlueprintImplementableEvent, Category = "ZERO|Character")
    void OnPlayerDefeated();

protected:
    virtual void BeginPlay() override;

private:
    void MoveForward(float Value);
    void MoveRight(float Value);
    void StartSprint();
    void StopSprint();
    void Dodge();
    void Attack();
    void SwordAura();
    void FrostNova();
    void Meteor();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera",
        meta = (AllowPrivateAccess = "true"))
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera",
        meta = (AllowPrivateAccess = "true"))
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat",
        meta = (AllowPrivateAccess = "true"))
    TObjectPtr<UZeroCombatComponent> CombatComponent;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement",
        meta = (AllowPrivateAccess = "true", ClampMin = "100.0"))
    float WalkSpeed = 420.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement",
        meta = (AllowPrivateAccess = "true", ClampMin = "100.0"))
    float SprintSpeed = 680.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement",
        meta = (AllowPrivateAccess = "true", ClampMin = "0.1"))
    float DodgeCooldown = 0.85f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character",
        meta = (AllowPrivateAccess = "true", ClampMin = "1.0"))
    float MaximumHealth = 100.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character",
        meta = (AllowPrivateAccess = "true"))
    float CurrentHealth = 100.0f;

    float LastDodgeTime = -100.0f;
    FTransform SpawnTransform;
};
