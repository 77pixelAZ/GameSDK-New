#pragma once

#include <CryCore/StaticInstanceList.h>
#include <CryPhysics/physinterface.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CrySchematyc/Env/Elements/EnvFunction.h>
#include <CrySchematyc/Env/Elements/EnvSignal.h>

#include "WeaponFireParams.h"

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

	// Ammo setup read by CWeaponComponent. A clip size of 0 means the weapon doesn't use ammo (unlimited).
	virtual int GetClipSize() const { return 0; }
	virtual int GetStartingReserveAmmo() const { return 0; }
	// True for weapons reloaded one round at a time (begin_reload, reload_shell x N, exit_reload fragments),
	// e.g. a pump shotgun. Firing with rounds in the clip interrupts this kind of reload.
	virtual bool ReloadsOneRoundAtATime() const { return false; }

	// Firing parameters read by CWeaponComponent for each shot.
	// Subclasses expose them as a Schematyc property so they can be tuned per weapon.
	virtual SWeaponFireParams GetFireParams() const { return SWeaponFireParams(); }
};