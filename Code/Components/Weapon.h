// Copyright 2016-2019 Crytek GmbH / Crytek Group. All rights reserved.
#pragma once

#include "Player.h"

#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CrySchematyc/Env/Elements/EnvSignal.h>
#include <CryCore/StaticInstanceList.h>
#include <CryPhysics/physinterface.h>
#include <CryEntitySystem/IEntitySystem.h>

#include <DefaultComponents/Geometry/StaticMeshComponent.h>
#include <DefaultComponents/Effects/ParticleComponent.h>

struct SWeaponFireParams;
struct SWeaponLauncherParams;

class CWeaponComponent final : public IEntityComponent
{
public:
	CWeaponComponent();
	virtual ~CWeaponComponent();

	// IEntityComponent
	virtual void Initialize() override;

	// Reflect type to set a unique identifier for this component
	static void ReflectType(Schematyc::CTypeDesc<CWeaponComponent>& desc)
	{
		desc.SetGUID("{A7822024-0228-4D13-AF99-043F418FA36D}"_cry_guid);

		desc.SetEditorCategory("Gameplay");
		desc.SetLabel("Weapon Component");
		desc.SetDescription("Component for a weapon");
		desc.SetComponentFlags({ IEntityComponent::EFlags::HideFromInspector, IEntityComponent::EFlags::Singleton });

		desc.AddMember(&CWeaponComponent::m_pDisplayName, 'dsn', "DisplayName", "Display Name", "Weapon display name", "Weapon Name");
		desc.AddMember(&CWeaponComponent::m_pAnimCodeName, 'acn', "AnimCodeName", "Animation Code Name", "Weapon name in animation code (e.g. Mannequin tags and fragments)", "Weapon Code Name");
		desc.AddMember(&CWeaponComponent::m_pWeaponType, 'wpt', "WeaponType", "Weapon Type", "Weapon type in animation code (e.g. AimPose)", "Weapon Type");
		desc.AddMember(&CWeaponComponent::m_pDamage, 'dmg', "Damage", "Damage", "Damage of the weapon", 5);
		desc.AddMember(&CWeaponComponent::PFX1MuzzleFlashEffect1P, 'mf1', "PFX1MuzzleFlashEffect1P", "Muzzle Flash Effect 1P (PFX1)", "Legacy PFX1 muzzle flash effect in firstperson", "weapon_fx.pistol.muzzle_flash.muzzle_flash_fp");
		desc.AddMember(&CWeaponComponent::MuzzleFlashAttachment1P, 'ma1', "MuzzleFlashAttachment1P", "Muzzle Flash Attachment 1P", "Attachment for muzzle flash effect in firstperson", "muzzleflash_effect");
		desc.AddMember(&CWeaponComponent::PFX1MuzzleFlashEffect3P, 'mf3', "PFX1MuzzleFlashEffect3P", "Muzzle Flash Effect 3P (PFX1)", "Legacy PFX1 muzzle flash effect in thirdperson", "weapon_fx.pistol.muzzle_flash.muzzle_flash_tp");
		desc.AddMember(&CWeaponComponent::MuzzleFlashOffset3P, 'mo3', "MuzzleFlashOffset3P", "Muzzle Flash Offset 3P", "Offset for muzzle flash effect in thirdperson", CryTransform::CTransform());
	}

	virtual Cry::Entity::EventFlags GetEventMask() const override;

	virtual void ProcessEvent(const SEntityEvent& event) override;
	// ~IEntityComponent

	void SetMesh(Schematyc::GeomFileName FilePath);
	void SetAnimationMesh(Schematyc::CharacterFileName FilePath);
	//void SetMeshTransform(CryTransform::CTransform transform);

	void SetDisplayName(Schematyc::CSharedString name);
	void SetWeaponType(Schematyc::CSharedString name);
	void SetAnimationCodeName(Schematyc::CSharedString name);
	void SetAnimationDatabase(Schematyc::MannequinAnimationDatabasePath FilePath);

	void SetShadowsOnly(bool shadowOnly);
	void SetMaterialOpacity(IStatObj* obj, int materialIndex, float opacity);

	void DoMuzzleFlash(Schematyc::ParticleEffectName effectName);
	void DoLegacyPFX1MuzzleFlash();

	void SetMuzzleFlashOffset3P(CryTransform::CTransform transform) { MuzzleFlashOffset3P = transform; }

	void QueueFragmentOnScopes(Schematyc::CSharedString fragment, bool trumpPreviousFragment);

	Schematyc::CSharedString m_pDisplayName;
	Schematyc::CSharedString m_pAnimCodeName;
	Schematyc::CSharedString m_pWeaponType;

	void AttachToHand();
	void AttachToBack();
	void AttachToNone();

	// Hides every other weapon in the owner's inventory (only the weapon in hand is visible)
	void HideOtherInventoryWeapons();
	// Cancels a reload in progress without refilling the clip
	void CancelReload();

	void Equip();
	void Holster();

	// Returns false if the weapon can't reload (clip full, no reserve ammo, already reloading)
	bool Reload();

	// Returns false if the weapon can't fire (previous fire animation still playing, reloading, empty clip)
	bool StartFire();
	void StopFire();

	void StartAltFire();
	void StopAltFire();
	// Aiming right now: alt fire held, not reloading
	bool IsAiming() const { return m_bAiming; }

	// Ammo. A weapon whose behavior has a clip size of 0 doesn't use ammo.
	// Reads clip size and reserve ammo from the weapon behavior component the first time it's called
	void InitializeAmmo();
	bool UsesAmmo() const { return m_clipSize > 0; }
	int GetClipSize() const { return m_clipSize; }
	int GetClipAmmo() const { return m_clipAmmo; }
	int GetReserveAmmo() const { return m_reserveAmmo; }
	bool IsReloading() const { return m_bReloadPending || m_roundReloadState != ERoundReloadState::None || m_bLauncherReloading; }
	// Underbarrel grenade launcher (Launcher property of the weapon behavior): fires, or reloads it when empty.
	// Returns false if the weapon has no launcher or can't use it now
	bool FireLauncher();
	bool HasLauncher() const { return m_bLauncherEnabled; }
	int GetLauncherAmmo() const { return m_launcherAmmo; }
	int GetLauncherReserve() const { return m_launcherReserve; }

	// Adds rounds to the reserve (e.g. from an ammo pickup). Returns false if the weapon doesn't use ammo.
	bool AddReserveAmmo(int amount);

	struct SEquip
	{
		SEquip() = default;
	};
	struct SHolster
	{
		SHolster() = default;
	};

	struct SReload
	{
		SReload() = default;
	};

	struct SStartFire
	{
		SStartFire() = default;
	};
	struct SStopFire
	{
		SStopFire() = default;
	};

	struct SStartAltFire
	{
		SStartAltFire() = default;
	};
	struct SStopAltFire
	{
		SStopAltFire() = default;
	};

protected:
	CItemComponent* m_pItemComponent = nullptr;
	Cry::DefaultComponents::CStaticMeshComponent* m_pMeshComponent = nullptr;
	Cry::DefaultComponents::CAdvancedAnimationComponent* m_pAnimationComponent = nullptr;

	// PFX1 particle emitters
	IParticleEmitter* m_pPFX1MuzzleFlashEmitter1P = nullptr;
	IParticleEmitter* m_pPFX1MuzzleFlashEmitter3P = nullptr;
	// Effect names and entity slots of the muzzle flash emitters, reloaded when the Fire group's effects change
	string m_muzzleFlashEffect1P;
	string m_muzzleFlashEffect3P;
	int m_muzzleFlashSlot1P = -1;
	int m_muzzleFlashSlot3P = -1;

	void UpdateMuzzleFlashEmitters();
	void UpdateMuzzleFlashEmitter(const string& effectName, string& currentEffectName, int& slot, IParticleEmitter*& pEmitter);

	Schematyc::CSharedString PFX1MuzzleFlashEffect1P;
	Schematyc::CSharedString MuzzleFlashAttachment1P;

	Schematyc::CSharedString PFX1MuzzleFlashEffect3P;
	CryTransform::CTransform MuzzleFlashOffset3P;

	int m_pDamage;
	int m_pWeaponPriority = 1;

	enum class EWeaponActionType
	{
		Other,
		Fire,
		Reload
	};

	void FinishReload();

	// Hitscan shot: one raycast per pellet from the owner's view, spread in a cone, damage applied on the server
	void FireShot();
	// Click played when trying to fire with an empty clip
	void PlayDryFireSound();
	// Fires one shot if the weapon can (fire rate / fire animation, reload, ammo).
	// bTriggerPressed is false for the repeated shots of an automatic weapon while the trigger is held.
	bool TryFire(bool bTriggerPressed);

	// Alt fire is held. The weapon stops aiming during a reload and aims again after it if it's still held
	bool m_bAltFireHeld = false;
	bool m_bAiming = false;
	void SetAiming(bool bAiming);

	bool m_bLauncherEnabled = false;
	int m_launcherAmmo = 0;
	int m_launcherReserve = 0;
	bool m_bLauncherReloading = false;
	float m_launcherReloadTime = 0.0f;
	// Seconds before the automatic reload after a launcher shot
	float m_launcherAutoReloadDelay = -1.0f;
	bool ReloadLauncher();
	void UpdateLauncher(float frameTime);
	void StopLauncherReload(bool bFinished);
	void SpawnGrenade(const SWeaponLauncherParams& params);

	// Automatic fire
	bool m_bTriggerHeld = false;
	// A shot was already fired since the trigger was pressed
	bool m_bBurstShotFired = false;
	float m_timeSinceLastShot = 1000.0f;

	// Continuous sound of an automatic burst (Burst Sound properties of the weapon's Fire group)
	void StartBurstSound(const SWeaponFireParams& params);
	void StopBurstSound();
	// Ends the burst sound when the next shot isn't coming: trigger released, clip empty, reload...
	void UpdateBurstSound();
	bool m_bBurstSoundPlaying = false;
	// Stop trigger matching the one the burst started with (the camera can change between 1P and 3P meanwhile)
	string m_burstStopSound;

	// One round at a time reload (pump shotgun): begin_reload -> reload_shell (one per round) -> exit_reload
	enum class ERoundReloadState
	{
		None,
		Begin,
		InsertRound
	};

	bool ReloadsOneRoundAtATime() const;
	CPlayerComponent* GetOwnerPlayer() const;
	// Plays a fragment on the owner's firstperson and thirdperson torso scopes
	void QueuePlayerReloadFragment(const char* szFragment);
	void UpdateRoundReload(float frameTime);
	void StartNextRoundOrExit();
	void StopRoundReload(bool playExitAnimation);

	ERoundReloadState m_roundReloadState = ERoundReloadState::None;
	// Time spent in the current reload step, as a safety net if a fragment never starts or never ends
	float m_roundReloadStepTime = 0.0f;
	// True while the given fragment type queued by QueueFragmentOnScopes is pending or playing
	bool IsActionActive(EWeaponActionType type) const;
	// True only while the given fragment type is actually playing
	bool IsActionPlaying(EWeaponActionType type) const;
	// The last shot isn't over yet: an automatic reload must wait
	bool IsLastShotPlaying() const;
	void LogAmmo(const char* szReason) const;

	IActionPtr m_pWeaponAction;
	EWeaponActionType m_weaponActionType = EWeaponActionType::Other;

	bool m_bAmmoInitialized = false;
	bool m_bReloadPending = false;
	int m_clipSize = 0;
	int m_clipAmmo = 0;
	int m_reserveAmmo = 0;
};