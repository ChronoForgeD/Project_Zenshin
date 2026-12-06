// Fill out your copyright notice in the Description page of Project Settings.

#include "AnimNotify_AttackHit.h"
#include "Components/CombatComponent.h"

void UAnimNotify_AttackHit::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                   const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (!MeshComp || !MeshComp->GetOwner()) return;

	UWorld* World = MeshComp->GetWorld();
	if (!World || !World->IsGameWorld()) return;   // skip the editor preview

	UCombatComponent* CombatComp = MeshComp->GetOwner()->FindComponentByClass<UCombatComponent>();
	if (!CombatComp) return;

	CombatComp->PerformHitCheck();
	
}
