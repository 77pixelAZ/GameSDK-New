#pragma once

#include "Components/WeaponBehavior.h"

// Assault rifle: automatic fire, 30 round clip, single-animation reload
class CRifleBehaviorComponent : public CWeaponBehaviorComponent
{
public:
	CRifleBehaviorComponent();
	virtual ~CRifleBehaviorComponent();

	// IEntityComponent
	virtual void Initialize() override;

	static void ReflectType(Schematyc::CTypeDesc<CRifleBehaviorComponent>& desc)
	{
		desc.SetGUID("{B3E5C2A7-4D19-4F6B-9A82-6E1C0D7F3B54}"_cry_guid);

		desc.SetEditorCategory("Gameplay");
		desc.SetLabel("Rifle");
		desc.SetDescription("Component for C++ assault rifle behavior");
		desc.SetComponentFlags({ IEntityComponent::EFlags::HideFromInspector, IEntityComponent::EFlags::Singleton });
		desc.AddBase<CWeaponBehaviorComponent>();

		desc.AddMember(&CRifleBehaviorComponent::m_ammoParams, 'ammo', "AmmoParams", "Ammo", "Ammo parameters of the assault rifle", GetDefaultAmmoParams());
		desc.AddMember(&CRifleBehaviorComponent::m_fireParams, 'fire', "FireParams", "Fire", "Firing parameters of the assault rifle", GetDefaultFireParams());
	}

	// Default rifle ammo: 30 round clip, 90 in reserve
	static SWeaponAmmoParams GetDefaultAmmoParams() { return SWeaponAmmoParams(30, 90); }

	// Default rifle firing parameters: damage 20, 1 pellet, 1.5 degrees spread, 200 m range, impulse 25,
	// 7 cm bullet holes, impact effects at 0.3 scale, automatic at 600 rounds per minute
	static SWeaponFireParams GetDefaultFireParams()
	{
		SWeaponFireParams params(20, 1, 1.5f, 200.0f, 25.0f, 0.07f, 0.3f);
		params.automatic = true;
		params.fireRate = 600.0f;
		// Recoil: 0.9 degrees up and up to 0.45 sideways per shot, max 9 up, recovers at 9 degrees/s
		params.SetRecoil(0.9f, 0.45f, 9.0f, 9.0f);
		params.SetMuzzleFlash("weapon_fx.scar.muzzle_flash.muzzle_flash_fp", "weapon_fx.scar.muzzle_flash.muzzle_flash_tp");
		params.SetDryFireSound("Play_w_rifle_dryfire_fp");
		return params;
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
