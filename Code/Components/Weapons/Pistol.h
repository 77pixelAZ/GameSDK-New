#pragma once

#include "Components/WeaponBehavior.h"

class CPistolBehaviorComponent : public CWeaponBehaviorComponent
{
public:
	CPistolBehaviorComponent();
	virtual ~CPistolBehaviorComponent();

	// IEntityComponent
	virtual void Initialize() override;

	/*virtual Cry::Entity::EventFlags GetEventMask() const override;
	virtual void ProcessEvent(const SEntityEvent& event) override;*/

	static void ReflectType(Schematyc::CTypeDesc<CPistolBehaviorComponent>& desc)
	{
		desc.SetGUID("{C5416B0C-4B55-456D-8B0B-26FE7CD9DD5A}"_cry_guid);

		desc.SetEditorCategory("Gameplay");
		desc.SetLabel("Pistol");
		desc.SetDescription("Component for C++ pistol behavior");
		desc.SetComponentFlags({ IEntityComponent::EFlags::HideFromInspector, IEntityComponent::EFlags::Singleton });
		desc.AddBase<CWeaponBehaviorComponent>();

		desc.AddMember(&CPistolBehaviorComponent::m_ammoParams, 'ammo', "AmmoParams", "Ammo", "Ammo parameters of the pistol", GetDefaultAmmoParams());
		desc.AddMember(&CPistolBehaviorComponent::m_fireParams, 'fire', "FireParams", "Fire", "Firing parameters of the pistol", GetDefaultFireParams());
	}

	// Default pistol ammo: 9 round clip, 18 in reserve
	static SWeaponAmmoParams GetDefaultAmmoParams() { return SWeaponAmmoParams(9, 18); }

	// Default pistol firing parameters: damage 25, 1 pellet, 0.5 degrees spread, 150 m range, impulse 30, 8 cm bullet holes, impact effects at 0.35 scale
	// Recoil: 2.5 degrees up and up to 0.6 sideways per shot, max 12 up, recovers at 10 degrees/s
	static SWeaponFireParams GetDefaultFireParams()
	{
		return SWeaponFireParams(25, 1, 0.5f, 150.0f, 30.0f, 0.08f, 0.35f)
			.SetRecoil(2.5f, 0.6f, 12.0f, 10.0f)
			.SetMuzzleFlash("weapon_fx.pistol.muzzle_flash.muzzle_flash_fp", "weapon_fx.pistol.muzzle_flash.muzzle_flash_tp")
			.SetDryFireSound("Play_w_pistol_dryfire_fp");
	}
	// ~IEntityComponent

	virtual void Equip() override;
	virtual void Holster() override;

	virtual void Reload() override;

	virtual void StartFire() override;
	virtual void StopFire() override;

	virtual void StartAltFire() override;
	virtual void StopAltFire() override;

	virtual SWeaponAmmoParams GetAmmoParams() const override { return m_ammoParams; }
	virtual SWeaponFireParams GetFireParams() const override { return m_fireParams; }

protected:
	SWeaponAmmoParams m_ammoParams = GetDefaultAmmoParams();
	SWeaponFireParams m_fireParams = GetDefaultFireParams();
};