// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Weapon.generated.h"

enum class EWeaponType : uint8;
class ABlasterPlayerController;
class ACasing;
class ABlasterCharacter;
class UWidgetComponent;
class USphereComponent;

UENUM(BlueprintType)
enum class EWeaponState : uint8
{
	EWS_Initial UMETA(DisplayName = "Initial"),	
	EWS_Equipped UMETA(DisplayName = "Equipped"),	
	EWS_Dropped UMETA(DisplayName = "Dropped"),	
	
	EWS_MAX UMETA(DisplayName = "DefaultMAX"),	
};

UENUM(BlueprintType)
enum class EFireType : uint8
{
	EFT_HitScan UMETA(DisplayName = "Hit Scan Weapon"),	
	EFT_Projectile UMETA(DisplayName = "Projectile Weapon"),
	EFT_Shotgun UMETA(DisplayName = "Shotgun Weapon"),
	
	EFT_MAX UMETA(DisplayName = "DefaultMAX"),	
};

UCLASS()
class FBLASTER_API AWeapon : public AActor
{
	GENERATED_BODY()
	
public:	
	AWeapon();
	virtual void Tick(float DeltaTime) override;
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	void SetHUDAmmo();
	void ShowPickupWidget(bool bShowWidget);
	virtual void Fire(const FVector& HitTarget);
	
	UPROPERTY(EditAnywhere, Category= "Crosshairs")
	TObjectPtr<UTexture2D> CrosshairsCenter;
	UPROPERTY(EditAnywhere, Category= "Crosshairs")
	TObjectPtr<UTexture2D> CrosshairsLeft;
	UPROPERTY(EditAnywhere, Category= "Crosshairs")
	TObjectPtr<UTexture2D> CrosshairsRight;
	UPROPERTY(EditAnywhere, Category= "Crosshairs")
	TObjectPtr<UTexture2D> CrosshairsTop;
	UPROPERTY(EditAnywhere, Category= "Crosshairs")
	TObjectPtr<UTexture2D> CrosshairsBottom;
	
	UPROPERTY(EditAnywhere, Category= "Zoom")
	float ZoomedFOV = 30.f;
	
	UPROPERTY(EditAnywhere, Category= "Zoom")
	float ZoomInterpSpeed = 20.f;
	
	UPROPERTY(EditAnywhere, Category= "Combat")
	float FireDelay = 0.15f;
	
	UPROPERTY(EditAnywhere, Category= "Combat")
	bool bAutomatic  = true;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<USoundBase> EquipSound;
	
	void Dropped();
	void AddAmmo(int32 AmmoToAdd);
	
protected:
	virtual void BeginPlay() override;
	virtual void OnRep_Owner() override;
	
	UFUNCTION()
	virtual void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); 
	UFUNCTION()
	virtual void OnSphereEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); 
	
	UPROPERTY()
	TObjectPtr<ABlasterCharacter> BlasterOwnerCharacter;
	UPROPERTY()
	TObjectPtr<ABlasterPlayerController> BlasterOwnerController;
	
	ABlasterCharacter* GetBlasterOwnerCharacter();
	ABlasterPlayerController* GetBlasterOwnerController();
	
private:
	UPROPERTY(VisibleAnywhere, Category= "Weapon Properties")
	TObjectPtr<USkeletalMeshComponent> WeaponMesh;
	
	UPROPERTY(VisibleAnywhere, Category= "Weapon Properties")
	TObjectPtr<USphereComponent> AreaSphere;
	
	UPROPERTY(VisibleAnywhere, Category= "Weapon Properties")
	TObjectPtr<UWidgetComponent> PickupWidget;
	
	UPROPERTY(EditAnywhere, Category= "Weapon Properties")
	TObjectPtr<UAnimationAsset> FireAnimation;
	
	UPROPERTY(EditAnywhere, Category= "Weapon Properties")
	TSubclassOf<ACasing> CasingClass;
	
	UPROPERTY(ReplicatedUsing=OnRep_WeaponState, VisibleAnywhere, Category= "Weapon Properties")
	EWeaponState WeaponState;
	
	UFUNCTION()
	void OnRep_WeaponState();
	
	/**
	 * Ammo
	 */
	UPROPERTY(EditAnywhere, ReplicatedUsing=OnRep_Ammon);
	int32 Ammo;
	
	UFUNCTION()
	void OnRep_Ammon();
	
	void SpendRound();
	
	UPROPERTY(EditAnywhere)
	int32 MagCapacity;
	
	UPROPERTY(EditAnywhere)
	EWeaponType WeaponType;
	
public:
	void SetWeaponState(EWeaponState State);
	FORCEINLINE USphereComponent* GetAreaSphere() const { return AreaSphere; }
	FORCEINLINE USkeletalMeshComponent* GetWeaponMesh() const { return WeaponMesh; }
	FORCEINLINE bool IsEmpty() const { return Ammo <= 0; }
	FORCEINLINE EWeaponType GetWeaponType() const { return WeaponType; }
	FORCEINLINE int32 GetAmmo() const { return Ammo; }
	FORCEINLINE int32 GetMagCapacity() const { return MagCapacity; }
	bool IsFull();
	
};
