#pragma once

#include <CryCore/StaticInstanceList.h>
#include <CryPhysics/physinterface.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CrySchematyc/Env/Elements/EnvFunction.h>
#include <CrySchematyc/Env/Elements/EnvSignal.h>

#include "WeaponFireParams.h"
#include "WeaponAmmoParams.h"
#include "WeaponAimParams.h"
#include "WeaponLauncherParams.h"

class CWeaponBehaviorComponent : public IEntityComponent
{
public:
	CWeaponBehaviorComponent();
	virtual ~CWeaponBehaviorComponent();

	// IEntityComponent
	virtual void Initialize() override;

	/*virtual Cry::Entity::EventFlags GetEventMask() const override;
	virtual void ProcessEvent(const SEntityEvent& event) override;*/

	static void ReflectType(Schematyc::CTypeDesc<CWeaponBehaviorComponent>& desc)
	{
		desc.SetGUID("{F7E549D5-2333-4459-B584-2D0FE3EAE513}"_cry_guid);

		desc.SetEditorCategory("Gameplay");
		desc.SetLabel("Weapon Behavior");
		desc.SetDescription("Component for C++ weapon behavior");
		desc.SetComponentFlags({ IEntityComponent::EFlags::HideFromInspector, IEntityComponent::EFlags::Singleton });
	}
	// ~IEntityComponent

	virtual void Equip();
	virtual void Holster();

	virtual void Reload();

	virtual void StartFire();
	virtual void StopFire();

	virtual void StartAltFire();
	virtual void StopAltFire();

	// The continuous burst sound started (the shots must not play their own sound) or stopped
	virtual void OnBurstSound(bool bPlaying) {}

	// Ammo and firing parameters read by CWeaponComponent.
	// Subclasses expose them as Schematyc properties ("Ammo" and "Fire") so every value can be tuned per weapon.
	virtual SWeaponAmmoParams GetAmmoParams() const { return SWeaponAmmoParams(); }
	virtual SWeaponFireParams GetFireParams() const { return SWeaponFireParams(); }
	// Aiming down the sights ("Aim" property)
	virtual SWeaponAimParams GetAimParams() const { return SWeaponAimParams(); }
	// Underbarrel grenade launcher ("Launcher" property)
	virtual SWeaponLauncherParams GetLauncherParams() const { return SWeaponLauncherParams(); }
};