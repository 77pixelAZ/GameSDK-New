#pragma once

#include "StdAfx.h"

#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CryEntitySystem/IEntitySystem.h>

#include "WeaponLauncherParams.h"

// Grenade fired by a weapon's launcher: a physics particle that explodes on impact once armed
class CGrenadeComponent final : public IEntityComponent
{
public:
	CGrenadeComponent() = default;
	virtual ~CGrenadeComponent() = default;

	static void ReflectType(Schematyc::CTypeDesc<CGrenadeComponent>& desc)
	{
		desc.SetGUID("{C3D8F1A2-6B4E-4C97-8E25-7A1F0B9D3E66}"_cry_guid);
		desc.SetLabel("Grenade");
		desc.SetDescription("Grenade fired by a weapon's launcher");
		desc.SetComponentFlags({ IEntityComponent::EFlags::HideFromInspector, IEntityComponent::EFlags::Singleton });
	}

	virtual Cry::Entity::EventFlags GetEventMask() const override;
	virtual void ProcessEvent(const SEntityEvent& event) override;

	// Starts the flight from the entity's position along direction. The shooter's physics is ignored by the grenade
	void Launch(const SWeaponLauncherParams& params, const Vec3& direction, EntityId shooterId);

private:
	void Explode(const Vec3& position, const Vec3& normal, int surfaceIndex);
	void PlaySound(const string& trigger, const Vec3& position) const;

	SWeaponLauncherParams m_params;
	EntityId m_shooterId = INVALID_ENTITYID;
	Vec3 m_launchPosition = ZERO;
	float m_age = 0.0f;
	bool m_bDud = false;
	bool m_bExploded = false;
};
