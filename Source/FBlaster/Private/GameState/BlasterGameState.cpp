// Fill out your copyright notice in the Description page of Project Settings.


#include "GameState/BlasterGameState.h"

#include "Net/UnrealNetwork.h"
#include "PlayerState/BlasterPlayerState.h"

void ABlasterGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ABlasterGameState, TopScoringPlayers);
}

void ABlasterGameState::UpdateTopScore(ABlasterPlayerState* ScoringPlayer)
{
	if (TopScoringPlayers.Num() == 0)
	{
		TopScore = ScoringPlayer->GetScore();
		TopScoringPlayers.Add(ScoringPlayer);
	} else if (TopScore == ScoringPlayer->GetScore())
	{
		TopScoringPlayers.AddUnique(ScoringPlayer);
	} else if (TopScore < ScoringPlayer->GetScore())
	{
		TopScoringPlayers.Empty();
		TopScore = ScoringPlayer->GetScore();
		TopScoringPlayers.AddUnique(ScoringPlayer);
	}
}
