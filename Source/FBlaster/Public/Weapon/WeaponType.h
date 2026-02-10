#pragma once

#define TRACE_LENGTH 80000.f

UENUM(BlueprintType)
enum class EWeaponType : uint8
{
	// Projectile Weapon
	EWT_AssaultRifle UMETA(DisplayName = "Assault Rifle"), // 步枪
	EWT_RocketLauncher UMETA(DisplayName = "Rocket Launcher"), // 火箭筒
	// Scan Weapon
	EWT_Pistol UMETA(DisplayName = "Pistol"), // 手枪
	EWT_SubmachineGun UMETA(DisplayName = "Submachine Gun"), // 冲锋枪
	EWT_Shotgun UMETA(DisplayName = "Shotgun"), // 散弹枪
	EWT_SniperRifle UMETA(DisplayName = "SniperRife"), // 狙击步枪
	EWT_GrenadeLauncher UMETA(DisplayName = "Grenade Launcher"), // 
	EWT_MAX UMETA(DisplayName = "DefauleMAX")  
};
