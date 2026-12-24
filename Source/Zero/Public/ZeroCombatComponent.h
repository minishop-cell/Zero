#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TimerManager.h"
#include "ZeroCombatComponent.generated.h"

class UAnimMontage;

UCLASS(ClassGroup = (ZERO), meta = (BlueprintSpawnableComponent))
class ZERO_API UZeroCombatComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UZeroCombatComponent();

    UFUNCTION(BlueprintCallable, Category = "ZERO|Combat")
    void Attack();

    UFUNCTION(BlueprintCallable, Category = "ZERO|Skills")
    void UseSwordAura();

    UFUNCTION(BlueprintCallable, Category = "ZERO|Skills")
    void UseFrostNova();

    UFUNCTION(BlueprintCallable, Category = "ZERO|Skills")
    void UseMeteor();

    UFUNCTION(BlueprintCallable, Category = "ZERO|Progression")
    void SetDescentLevel(int32 NewLevel);

    UFUNCTION(BlueprintImplementableEvent, Category = "ZERO|Combat")
    void OnCombatAction(FName ActionName, FVector TargetLocation);

    void NotifyAction(FName ActionName, const FVector& TargetLocation);

protected:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ZERO|Combat")
    TObjectPtr<UAnimMontage> AttackMontage;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ZERO|Combat")
    float BaseAttackDamage = 18.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ZERO|Skills")
    float SwordAuraDamage = 42.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ZERO|Skills")
    float FrostNovaDamage = 32.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ZERO|Skills")
    float MeteorDamage = 95.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ZERO|Combat")
    float AttackRange = 260.0f;

private:
    void ApplyComboHit();
    void ApplyAreaDamage(const FVector& Center, float Radius, float Damage,
        FName ActionName);
    bool IsSkillReady(int32 SkillIndex, int32 RequiredLevel) const;
    void StartSkillCooldown(int32 SkillIndex, float CooldownSeconds);

    int32 DescentLevel = 300;
    int32 ComboStep = 0;
    float LastAttackTime = -100.0f;
    float NextAttackTime = 0.0f;
    float SkillReadyAt[3] = { 0.0f, 0.0f, 0.0f };
    FTimerHandle AttackImpactTimer;
};
