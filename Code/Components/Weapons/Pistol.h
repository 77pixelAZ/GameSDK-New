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

		desc.AddMember(&CPistolBehaviorComponent::m_fireParams, 'fire', "FireParams", "Fire", "Firing parameters of the pistol", GetDefaultFireParams());
	}

	// Default pistol firing parameters: damage 25, 1 pellet, 0.5 degrees spread, 150 m range, impulse 30, 8 cm bullet holes
	static SWeaponFireParams GetDefaultFireParams() { return SWeaponFireParams(25, 1, 0.5f, 150.0f, 30.0f, 0.08f); }
	// ~IEntityComponent

	virtual void Equip() override;
	virtual void Holster() override;

	virtual void Reload() override;

	virtual void StartFire() override;
	virtual void StopFire() override;

	virtual void StartAltFire() override;
	virtual void StopAltFire() override;

	virtual int GetClipSize() const override { return 9; }
	virtual int GetStartingReserveAmmo() const override { return 18; }

	virtual SWeaponFireParams GetFireParams() const override { return m_fireParams; }

protected:
	SWeaponFireParams m_fireParams = GetDefaultFireParams();
};