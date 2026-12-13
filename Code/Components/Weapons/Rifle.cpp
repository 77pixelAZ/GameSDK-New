#include "StdAfx.h"
#include "Rifle.h"

#include <DefaultComponents/Geometry/AdvancedAnimationComponent.h>

namespace
{
	static void RegisterRifleBehaviorComponent(Schematyc::IEnvRegistrar& registrar)
	{
		Schematyc::CEnvRegistrationScope scope = registrar.Scope(IEntity::GetEntityScopeGUID());
		{
			Schematyc::CEnvRegistrationScope componentScope = scope.Register(SCHEMATYC_MAKE_ENV_COMPONENT(CRifleBehaviorComponent));
		}
	}

	CRY_STATIC_AUTO_REGISTER_FUNCTION(&RegisterRifleBehaviorComponent);
}

CRifleBehaviorComponent::CRifleBehaviorComponent()
{
}

CRifleBehaviorComponent::~CRifleBehaviorComponent()
{
}

void CRifleBehaviorComponent::Initialize()
{
}

void CRifleBehaviorComponent::Equip()
{
	// The rifle's fire sounds in rifleSounds.adb are tagged "single" (single shot fire mode):
	// without this tag on the weapon's action controller the fire fragment would play no sound
	SetSingleShotSound(true);
}

void CRifleBehaviorComponent::OnBurstSound(bool bPlaying)
{
	// The burst loop already contains the sound of every shot
	SetSingleShotSound(!bPlaying);
}

void CRifleBehaviorComponent::SetSingleShotSound(bool bEnabled)
{
	if (auto* pAnimationComponent = m_pEntity->GetComponent<Cry::DefaultComponents::CAdvancedAnimationComponent>())
	{
		if (pAnimationComponent->GetActionController())
		{
			pAnimationComponent->SetTag("single", bEnabled);
		}
	}
}

void CRifleBehaviorComponent::Holster()
{
}

void CRifleBehaviorComponent::Reload()
{
}

void CRifleBehaviorComponent::StartFire()
{
}

void CRifleBehaviorComponent::StopFire()
{
}

void CRifleBehaviorComponent::StartAltFire()
{
}

void CRifleBehaviorComponent::StopAltFire()
{
}
