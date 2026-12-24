#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ZeroEnemyCharacter.generated.h"

UCLASS()
class ZERO_API AZeroEnemyCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AZeroEnemyCharacter();

    virtual void Tick(float DeltaSeconds) override;
    virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
        AController* EventInstigator, AActor* DamageCauser) override;

    UFUNCTION(BlueprintImplementableEvent, Category = "ZERO|Enemy")
    void OnEnemyDefeated();

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ZERO|Enemy",
        meta = (AllowPrivateAccess = "true", ClampMin = "1.0"))
    float MaximumHealth = 120.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ZERO|Enemy",
        meta = (AllowPrivateAccess = "true", ClampMin = "0.0"))
    float AttackDamage = 12.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ZERO|Enemy",
        meta = (AllowPrivateAccess = "true", ClampMin = "100.0"))
    float DetectionRange = 1800.0f;

    float CurrentHealth = 120.0f;
    float NextAttackTime = 0.0f;
};
