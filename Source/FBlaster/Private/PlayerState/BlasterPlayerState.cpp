// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerState/BlasterPlayerState.h"

#include "Character/BlasterCharacter.h"
#include "Net/UnrealNetwork.h"
#include "PlayerController/BlasterPlayerController.h"

void ABlasterPlayerState::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ABlasterPlayerState, Defeats);
}

void ABlasterPlayerState::OnRep_Score()
{
	Super::OnRep_Score();
	if (GetController())
	{
		Controller->SetHUDScore(GetScore());
	}
}

void ABlasterPlayerState::OnRep_Defeats()
{
	if (GetController())
	{
		Controller->SetHUDDefeats(Defeats);
	}
}

void ABlasterPlayerState::AddToScore(float ScoreAmount)
{
	SetScore(GetScore() + ScoreAmount);
	if (GetController())
	{
		Controller->SetHUDScore(GetScore());
	}
}

void ABlasterPlayerState::AddToDefeats(int32 DefeatsAmount)
{
	Defeats += DefeatsAmount;
	if (GetController())
	{
		Controller->SetHUDDefeats(Defeats);
	}
}

ABlasterCharacter* ABlasterPlayerState::GetCharacter()
{
	if (Character == nullptr)
	{
		Character = Cast<ABlasterCharacter>(GetPawn());
	}
	return Character;
}

ABlasterPlayerController* ABlasterPlayerState::GetController()
{
	if (Controller == nullptr)
	{
		if (GetCharacter()) {
			Controller = Cast<ABlasterPlayerController>(Character->Controller);
		}
	}
	return Controller;
}