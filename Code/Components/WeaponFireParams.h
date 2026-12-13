#pragma once

#include <CrySchematyc/Reflection/TypeDesc.h>
#include <CrySerialization/IArchive.h>
#include <CrySerialization/STL.h>
#include <CrySerialization/Decorators/ResourcesAudio.h>

// Firing parameters of a weapon, exposed as a property of each weapon behavior component (Pistol, Shotgun, ...)
// so they can be tuned per weapon in the Schematyc editor.
struct SWeaponFireParams
{
	// Damage dealt by each pellet that hits (a pistol fires 1 pellet, a shotgun several)
	int damage = 10;
	// Raycasts per shot
	int pellets = 1;
	// Half angle of the cone the pellets are randomly spread in, in degrees (0 = perfectly accurate)
	float spreadAngle = 0.0f;
	// Maximum distance a pellet can hit at, in meters
	float range = 150.0f;
	// Impulse applied to physicalized objects hit by each pellet
	float impactImpulse = 30.0f;
	// Size of the bullet hole left by each pellet on surfaces, in meters (0 = no bullet holes)
	float bulletHoleSize = 0.08f;
	// How long bullet holes stay, in seconds
	float bulletHoleLifetime = 60.0f;
	// Size of the impact particle effect (sparks, dust, splinters...) of each pellet (0 = no impact effects)
	float impactEffectScale = 1.0f;
	// Audio trigger played when firing with an empty clip (empty = no sound)
	string dryFireSound;
	// Keeps firing while the trigger is held
	bool automatic = false;
	// Maximum rounds per minute (0 = the next shot waits for the fire animation to finish)
	float fireRate = 0.0f;
	// Continuous burst sound of an automatic weapon, from the second shot until the trigger is released.
	// The start triggers play a loop, which should have as many shots per minute as fireRate; the stop triggers end it
	// and play the tail. Empty = every shot plays its own sound
	string burstStartSound1P;
	string burstStopSound1P;
	string burstStartSound3P;
	string burstStopSound3P;
	// Recoil: how far each shot kicks the view up, in degrees
	float recoilPitch = 0.0f;
	// Recoil: maximum random sideways kick of each shot, in degrees (left or right)
	float recoilYaw = 0.0f;
	// Recoil: maximum total upward kick accumulated by consecutive shots, in degrees
	float recoilMaxPitch = 10.0f;
	// Recoil: speed the view returns to where it was aimed, in degrees per second
	float recoilRecovery = 10.0f;
	// Recoil: pause after the last shot before the view starts recovering, in seconds
	// (keeps automatic fire from recovering its own recoil while still firing)
	float recoilRecoveryDelay = 0.15f;
	// Movement of the weapon model in firstperson, on top of the recoil of the view: how far each shot pushes it
	// back (meters), raises its muzzle and turns and tilts it to a random side (degrees)
	float kickBack = 0.0f;
	float kickUp = 0.0f;
	float kickSideways = 0.0f;
	float kickRoll = 0.0f;
	// The weapon returns like a spring: oscillations per second, and how fast they die out (1 = no oscillation)
	float kickFrequency = 5.0f;
	float kickDamping = 0.45f;
	// Legacy (PFX1) muzzle flash effects in firstperson and thirdperson (empty = no muzzle flash)
	string muzzleFlash1P = "weapon_fx.pistol.muzzle_flash.muzzle_flash_fp";
	string muzzleFlash3P = "weapon_fx.pistol.muzzle_flash.muzzle_flash_tp";

	SWeaponFireParams() = default;
	SWeaponFireParams(int damage_, int pellets_, float spreadAngle_, float range_, float impactImpulse_, float bulletHoleSize_, float impactEffectScale_ = 1.0f)
		: damage(damage_), pellets(pellets_), spreadAngle(spreadAngle_), range(range_), impactImpulse(impactImpulse_), bulletHoleSize(bulletHoleSize_), impactEffectScale(impactEffectScale_)
	{}

	SWeaponFireParams& SetRecoil(float pitch, float yaw, float maxPitch, float recovery)
	{
		recoilPitch = pitch;
		recoilYaw = yaw;
		recoilMaxPitch = maxPitch;
		recoilRecovery = recovery;
		return *this;
	}

	SWeaponFireParams& SetKick(float back, float up, float sideways, float roll)
	{
		kickBack = back;
		kickUp = up;
		kickSideways = sideways;
		kickRoll = roll;
		return *this;
	}

	SWeaponFireParams& SetMuzzleFlash(const char* szEffect1P, const char* szEffect3P)
	{
		muzzleFlash1P = szEffect1P;
		muzzleFlash3P = szEffect3P;
		return *this;
	}

	SWeaponFireParams& SetDryFireSound(const char* szTrigger)
	{
		dryFireSound = szTrigger;
		return *this;
	}

	SWeaponFireParams& SetBurstSound(const char* szStart1P, const char* szStop1P, const char* szStart3P, const char* szStop3P)
	{
		burstStartSound1P = szStart1P;
		burstStopSound1P = szStop1P;
		burstStartSound3P = szStart3P;
		burstStopSound3P = szStop3P;
		return *this;
	}

	bool operator==(const SWeaponFireParams& other) const
	{
		return damage == other.damage
			&& pellets == other.pellets
			&& spreadAngle == other.spreadAngle
			&& range == other.range
			&& impactImpulse == other.impactImpulse
			&& bulletHoleSize == other.bulletHoleSize
			&& bulletHoleLifetime == other.bulletHoleLifetime
			&& impactEffectScale == other.impactEffectScale
			&& dryFireSound == other.dryFireSound
			&& automatic == other.automatic
			&& fireRate == other.fireRate
			&& burstStartSound1P == other.burstStartSound1P
			&& burstStopSound1P == other.burstStopSound1P
			&& burstStartSound3P == other.burstStartSound3P
			&& burstStopSound3P == other.burstStopSound3P
			&& recoilPitch == other.recoilPitch
			&& recoilYaw == other.recoilYaw
			&& recoilMaxPitch == other.recoilMaxPitch
			&& recoilRecovery == other.recoilRecovery
			&& recoilRecoveryDelay == other.recoilRecoveryDelay
			&& kickBack == other.kickBack
			&& kickUp == other.kickUp
			&& kickSideways == other.kickSideways
			&& kickRoll == other.kickRoll
			&& kickFrequency == other.kickFrequency
			&& kickDamping == other.kickDamping
			&& muzzleFlash1P == other.muzzleFlash1P
			&& muzzleFlash3P == other.muzzleFlash3P;
	}

	void Serialize(Serialization::IArchive& archive)
	{
		archive(damage, "damage", "Damage (per pellet)");
		archive(pellets, "pellets", "Pellets per Shot");
		archive(spreadAngle, "spreadAngle", "Spread Angle (degrees)");
		archive(range, "range", "Range (m)");
		archive(impactImpulse, "impactImpulse", "Impact Impulse");
		archive(bulletHoleSize, "bulletHoleSize", "Bullet Hole Size (m)");
		archive(bulletHoleLifetime, "bulletHoleLifetime", "Bullet Hole Lifetime (s)");
		archive(impactEffectScale, "impactEffectScale", "Impact Effect Scale");
		archive(Serialization::AudioTrigger(dryFireSound), "dryFireSound", "Dry Fire Sound");
		archive(automatic, "automatic", "Automatic");
		archive(fireRate, "fireRate", "Fire Rate (rounds/min, 0 = animation)");
		archive(Serialization::AudioTrigger(burstStartSound1P), "burstStartSound1P", "Burst Sound Start 1P (empty = one sound per shot)");
		archive(Serialization::AudioTrigger(burstStopSound1P), "burstStopSound1P", "Burst Sound Stop 1P");
		archive(Serialization::AudioTrigger(burstStartSound3P), "burstStartSound3P", "Burst Sound Start 3P (empty = one sound per shot)");
		archive(Serialization::AudioTrigger(burstStopSound3P), "burstStopSound3P", "Burst Sound Stop 3P");
		archive(recoilPitch, "recoilPitch", "Recoil Up per Shot (degrees)");
		archive(recoilYaw, "recoilYaw", "Recoil Sideways per Shot (degrees)");
		archive(recoilMaxPitch, "recoilMaxPitch", "Recoil Max Up (degrees)");
		archive(recoilRecovery, "recoilRecovery", "Recoil Recovery (degrees/s)");
		archive(recoilRecoveryDelay, "recoilRecoveryDelay", "Recoil Recovery Delay (s)");
		archive(kickBack, "kickBack", "Weapon Kick Back per Shot (m)");
		archive(kickUp, "kickUp", "Weapon Kick Up per Shot (degrees)");
		archive(kickSideways, "kickSideways", "Weapon Kick Sideways per Shot (degrees)");
		archive(kickRoll, "kickRoll", "Weapon Kick Roll per Shot (degrees)");
		archive(kickFrequency, "kickFrequency", "Weapon Kick Oscillations per Second");
		archive(kickDamping, "kickDamping", "Weapon Kick Damping (1 = no oscillation)");
		archive(muzzleFlash1P, "muzzleFlash1P", "Muzzle Flash 1P (PFX1 effect)");
		archive(muzzleFlash3P, "muzzleFlash3P", "Muzzle Flash 3P (PFX1 effect)");
	}

	static void ReflectType(Schematyc::CTypeDesc<SWeaponFireParams>& desc)
	{
		desc.SetGUID("{6D0B3C55-8E3A-4C2F-9B1D-2F7A4E9C1B83}"_cry_guid);
		desc.SetLabel("Weapon Fire Parameters");
		desc.SetDescription("Damage, pellets, spread, range and impact impulse of a weapon shot");
	}
};
