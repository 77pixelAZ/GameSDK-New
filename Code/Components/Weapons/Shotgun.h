#pragma once

#include "Components/WeaponBehavior.h"

class CShotgunBehaviorComponent : public CWeaponBehaviorComponent
{
public:
	CShotgunBehaviorComponent();
	virtual ~CShotgunBehaviorComponent();

	// IEntityComponent
	virtual void Initialize() override;

	/*virtual Cry::Entity::EventFlags GetEventMask() const override;
	virtual void ProcessEvent(const SEntityEvent& event) override;*/

	static void ReflectType(Schematyc::CTypeDesc<CShotgunBehaviorComponent>& desc)
	{
		desc.SetGUID("{75A31896-0FEB-4FEA-B4B5-B8BDC4C689B3}"_cry_guid);

		desc.SetEditorCategory("Gameplay");
		desc.SetLabel("Shotgun");
		desc.SetDescription("Component for C++ Shotgun behavior");
		desc.SetComponentFlags({ IEntityComponent::EFlags::HideFromInspector, IEntityComponent::EFlags::Singleton });
		desc.AddBase<CWeaponBehaviorComponent>();

		desc.AddMember(&CShotgunBehaviorComponent::m_ammoParams, 'ammo', "AmmoParams", "Ammo", "Ammo parameters of the shotgun", GetDefaultAmmoParams());
		desc.AddMember(&CShotgunBehaviorComponent::m_fireParams, 'fire', "FireParams", "Fire", "Firing parameters of the shotgun", GetDefaultFireParams());
	}

	// Default shotgun ammo: 8 round clip, 32 in reserve, reloaded one shell at a time
	static SWeaponAmmoParams GetDefaultAmmoParams() { return SWeaponAmmoParams(8, 32, true); }

	// Default shotgun firing parameters: damage 12 per pellet, 8 pellets, 4 degrees spread, 40 m range, impulse 15 per pellet, 5 cm bullet holes, impact effects at 0.2 scale
	// Recoil: 7 degrees up and up to 1.5 sideways per shot, max 20 up, recovers at 14 degrees/s
	// The shotgun's own dry fire trigger is silent in SDL Mixer (do_nothing.ogg), so the rifle one is used
	static SWeaponFireParams GetDefaultFireParams()
	{
		return SWeaponFireParams(12, 8, 4.0f, 40.0f, 15.0f, 0.05f, 0.2f)
			.SetRecoil(7.0f, 1.5f, 20.0f, 14.0f)
			.SetMuzzleFlash("weapon_fx.scar.muzzle_flash.muzzle_flash_fp", "weapon_fx.scar.muzzle_flash.muzzle_flash_tp")
			.SetDryFireSound("Play_w_rifle_dryfire_fp");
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