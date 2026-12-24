#include "ZeroCombatComponent.h"

#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "CollisionQueryParams.h"
#include "CollisionShape.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "GameFramework/Controller.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

UZeroCombatComponent::UZeroCombatComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UZeroCombatComponent::Attack()
{
    ACharacter* Character = Cast<ACharacter>(GetOwner());
    if (!Character)
    {
        return;
    }

    const float Now = GetWorld()->GetTimeSeconds();
    if (Now < NextAttackTime)
    {
        return;
    }

    ComboStep = Now - LastAttackTime <= 0.9f ? (ComboStep % 3) + 1 : 1;
    LastAttackTime = Now;
    NextAttackTime = Now + 0.32f;

    if (UAnimInstance* AnimInstance = Character->GetMesh()->GetAnimInstance())
    {
        static const FName ComboSections[] = {
            TEXT("Combo1"), TEXT("Combo2"), TEXT("Combo3")
        };
        if (UAnimMontage* Montage = AttackMontage.Get())
        {
            if (AnimInstance->Montage_IsPlaying(Montage))
            {
                AnimInstance->Montage_JumpToSection(ComboSections[ComboStep - 1], Montage);
            }
            else
            {
                AnimInstance->Montage_Play(Montage);
                AnimInstance->Montage_JumpToSection(ComboSections[ComboStep - 1], Montage);
            }
        }
    }

    GetWorld()->GetTimerManager().ClearTimer(AttackImpactTimer);
    GetWorld()->GetTimerManager().SetTimer(
        AttackImpactTimer, this, &UZeroCombatComponent::ApplyComboHit, 0.18f, false);
}

void UZeroCombatComponent::ApplyComboHit()
{
    ACharacter* Character = Cast<ACharacter>(GetOwner());
    if (!Character)
    {
        return;
    }

    const FVector Forward = Character->GetActorForwardVector();
    const FVector Center = Character->GetActorLocation() + Forward * (AttackRange * 0.55f);
    const float Damage = BaseAttackDamage * (ComboStep == 3 ? 1.8f : 1.0f);
    TArray<FOverlapResult> Hits;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(ZeroSwordAttack), false, Character);
    const FCollisionShape Shape = FCollisionShape::MakeSphere(AttackRange * 0.68f);

    if (GetWorld()->OverlapMultiByChannel(
        Hits, Center, FQuat::Identity, ECC_Pawn, Shape, Params))
    {
        TSet<AActor*> DamagedActors;
        for (const FOverlapResult& Hit : Hits)
        {
            AActor* Target = Hit.GetActor();
            if (!Target || Target == Character || DamagedActors.Contains(Target))
            {
                continue;
            }

            const FVector ToTarget = (Target->GetActorLocation() - Character->GetActorLocation())
                .GetSafeNormal2D();
            if (FVector::DotProduct(Forward, ToTarget) < 0.1f)
            {
                continue;
            }

            DamagedActors.Add(Target);
            UGameplayStatics::ApplyDamage(
                Target, Damage, Character->GetController(), Character, nullptr);
        }
    }

    NotifyAction(FName(*FString::Printf(TEXT("Combo%d"), ComboStep)), Center);
}

void UZeroCombatComponent::UseSwordAura()
{
    if (!IsSkillReady(0, 299))
    {
        return;
    }

    AActor* Owner = GetOwner();
    StartSkillCooldown(0, 8.0f);
    ApplyAreaDamage(Owner->GetActorLocation(), 650.0f, SwordAuraDamage, TEXT("SwordAura"));
}

void UZeroCombatComponent::UseFrostNova()
{
    if (!IsSkillReady(1, 295))
    {
        return;
    }

    AActor* Owner = GetOwner();
    StartSkillCooldown(1, 12.0f);
    ApplyAreaDamage(Owner->GetActorLocation(), 850.0f, FrostNovaDamage, TEXT("FrostNova"));
}

void UZeroCombatComponent::UseMeteor()
{
    if (!IsSkillReady(2, 290))
    {
        return;
    }

    AActor* Owner = GetOwner();
    const FVector Target = Owner->GetActorLocation() + Owner->GetActorForwardVector() * 900.0f;
    StartSkillCooldown(2, 22.0f);
    ApplyAreaDamage(Target, 500.0f, MeteorDamage, TEXT("Meteor"));
}

void UZeroCombatComponent::ApplyAreaDamage(
    const FVector& Center, float Radius, float Damage, FName ActionName)
{
    AActor* Owner = GetOwner();
    if (!Owner)
    {
        return;
    }

    TArray<FOverlapResult> Hits;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(ZeroSkillDamage), false, Owner);
    if (GetWorld()->OverlapMultiByChannel(
        Hits, Center, FQuat::Identity, ECC_Pawn,
        FCollisionShape::MakeSphere(Radius), Params))
    {
        TSet<AActor*> DamagedActors;
        for (const FOverlapResult& Hit : Hits)
        {
            AActor* Target = Hit.GetActor();
            if (Target && Target != Owner && !DamagedActors.Contains(Target))
            {
                DamagedActors.Add(Target);
                UGameplayStatics::ApplyDamage(
                    Target, Damage, Owner->GetInstigatorController(), Owner, nullptr);
            }
        }
    }

    NotifyAction(ActionName, Center);
}

bool UZeroCombatComponent::IsSkillReady(int32 SkillIndex, int32 RequiredLevel) const
{
    return SkillIndex >= 0 && SkillIndex < UE_ARRAY_COUNT(SkillReadyAt)
        && DescentLevel <= RequiredLevel
        && GetWorld()->GetTimeSeconds() >= SkillReadyAt[SkillIndex];
}

void UZeroCombatComponent::StartSkillCooldown(int32 SkillIndex, float CooldownSeconds)
{
    SkillReadyAt[SkillIndex] = GetWorld()->GetTimeSeconds() + CooldownSeconds;
}

void UZeroCombatComponent::SetDescentLevel(int32 NewLevel)
{
    DescentLevel = FMath::Clamp(NewLevel, 0, 300);
}

void UZeroCombatComponent::NotifyAction(FName ActionName, const FVector& TargetLocation)
{
    OnCombatAction(ActionName, TargetLocation);
}
