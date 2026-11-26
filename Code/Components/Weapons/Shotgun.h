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

		desc.AddMember(&CShotgunBehaviorComponent::m_fireParams, 'fire', "FireParams", "Fire", "Firing parameters of the shotgun", GetDefaultFireParams());
	}

	// Default shotgun firing parameters: damage 12 per pellet, 8 pellets, 4 degrees spread, 40 m range, impulse 15 per pellet, 5 cm bullet holes
	static SWeaponFireParams GetDefaultFireParams() { return SWeaponFireParams(12, 8, 4.0f, 40.0f, 15.0f, 0.05f); }
	// ~IEntityComponent

	virtual void Equip() override;
	virtual void Holster() override;

	virtual void Reload() override;

	virtual void StartFire() override;
	virtual void StopFire() override;

	virtual void StartAltFire() override;
	virtual void StopAltFire() override;

	virtual int GetClipSize() const override { return 8; }
	virtual int GetStartingReserveAmmo() const override { return 32; }
	virtual bool ReloadsOneRoundAtATime() const override { return true; }

	virtual SWeaponFireParams GetFireParams() const override { return m_fireParams; }

protected:
	SWeaponFireParams m_fireParams = GetDefaultFireParams();
};