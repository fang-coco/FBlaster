// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "BlasterPlayerController.generated.h"

class UCharacterOverlay;
class ABlasterHUD;
/**
 * 
 */
UCLASS()
class FBLASTER_API ABlasterPlayerController : public APlayerController
{
	GENERATED_BODY()
public:
	void SetHUDHealth(float Health, float MaxHealth);
	void SetHUDScore(float Score);
	void SetHUDDefeats(int32 Defeats);
	void SetHUDWeaponAmmo(int32 Ammo);
	void SetHUDCarriedAmmo(int32 Ammo);
	void SetHUDMatchCountdown(float CountdownTime);
	void SetHUDAnnouncementCountdown(float CountdownTime);
	virtual void OnPossess(APawn* InPawn) override;
	virtual void Tick(float DeltaSeconds) override;
	
	virtual float GetServerTime();
	virtual void ReceivedPlayer() override;
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	void OnMatchStateSet(FName State);
	void HandleMatchHasStarted();
	void HandleCooldown();
protected:
	virtual void BeginPlay() override;
	void SetHUDTime();
	void PollInit();
	
	UPROPERTY(EditAnywhere, Category = "TimeSync")
	float TimeSyncFrequency = 5.f;
	
	float TimeSyncRunningTime = 0.f;
	void CheckTimeSync(float DeltaTime);
	
	UFUNCTION(Server, Reliable)
	void ServerCheckMatchState();
	
	UFUNCTION(Client, Reliable)
	void ClientJoinMidGame(FName StateOfMatch, float Warmup, float Match, float Cooldown, float StartingTime);
	
private:
	UPROPERTY()
	TObjectPtr<ABlasterHUD> BlasterHUD;
	
	float MatchTime = 0.f;
	float LevelStartingTime = 0.f;
	float WarmupTime = 0.f;
	float CooldownTime = 0.f;
	
	int32 CountdownInt = 0;
	
	/**
	 * Sync time between server and client
	 */
	
	UFUNCTION(Server, Reliable)
	void ServerRequestServerTime(float TimeOfClientRequest);
	UFUNCTION(Client, Reliable)
	void ClientRequestServerTime(float TimeOfClientRequest, float TimeServerReceivedClientRequest);
	float ClientServerDelta = 0.f;
	
	
	/**
	 * HUD Character Overlay
	 */
	UPROPERTY(ReplicatedUsing=OnRep_MatchState)
	FName MatchState;
	
	UFUNCTION()
	void OnRep_MatchState();
	
	UPROPERTY()
	TObjectPtr<UCharacterOverlay> CharacterOverlay;
	bool bInitializeCharacterOverlay = false;
	
	float HUDHealth;
	float HUDMaxHealth;
	float HUDScore;
	float HUDDefeats;
	
};
