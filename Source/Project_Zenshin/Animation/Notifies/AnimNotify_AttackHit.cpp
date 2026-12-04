// Fill out your copyright notice in the Description page of Project Settings.

#include "AnimNotify_AttackHit.h"
#include "Components/CombatComponent.h"

void UAnimNotify_AttackHit::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                   const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);
	
	USkeletalMeshComponent* SkeletalMeshComp = MeshComp;
	if (!SkeletalMeshComp) return;
	
	UCombatComponent* CombatComp = SkeletalMeshComp->GetOwner()->FindComponentByClass<UCombatComponent>();
	if (!CombatComp) return;
	
	CombatComp->PerformHitCheck();
	
}
