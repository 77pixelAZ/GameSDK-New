#include "StdAfx.h"
#include "AmmoPickup.h"

#include "Player.h"
#include "Inventory.h"
#include "Weapon.h"
#include "Weapons/Pistol.h"
#include "Weapons/Shotgun.h"
#include "Weapons/Rifle.h"

#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CryCore/StaticInstanceList.h>
#include <CryAudio/IAudioSystem.h>
#include <Cry3DEngine/IRenderNode.h>

namespace
{
	static void RegisterAmmoPickupComponent(Schematyc::IEnvRegistrar& registrar)
	{
		Schematyc::CEnvRegistrationScope scope = registrar.Scope(IEntity::GetEntityScopeGUID());
		{
			scope.Register(SCHEMATYC_MAKE_ENV_COMPONENT(CAmmoPickupComponent));
		}
	}

	CRY_STATIC_AUTO_REGISTER_FUNCTION(&RegisterAmmoPickupComponent);
}

void CAmmoPickupComponent::Initialize()
{
	ApplyModel();
	ResetPickup();
}

Cry::Entity::EventFlags CAmmoPickupComponent::GetEventMask() const
{
	return
		Cry::Entity::EEvent::Update |
		Cry::Entity::EEvent::Reset |
		Cry::Entity::EEvent::EditorPropertyChanged;
}

void CAmmoPickupComponent::ProcessEvent(const SEntityEvent& event)
{
	switch (event.event)
	{
	case Cry::Entity::EEvent::EditorPropertyChanged:
	{
		ApplyModel();
		ResetPickup();
	}
	break;
	case Cry::Entity::EEvent::Reset:
	{
		// Entering or leaving game mode in the editor: available again, back to its original pose
		ResetPickup();
	}
	break;
	case Cry::Entity::EEvent::Update:
	{
		UpdatePickup(event.fParam[0]);
	}
	break;
	}
}

const char* CAmmoPickupComponent::GetModelPath() const
{
	if (!m_model.value.empty())
		return m_model.value.c_str();

	// Thirdperson models of the weapons (same as in their Schematyc construction graphs)
	switch (m_ammoType)
	{
	case EAmmoPickupType::Shotgun:
		return "Objects/Weapons/shotgun/shotgun_tp.cgf";
	case EAmmoPickupType::Rifle:
		return "Objects/Weapons/rifle/rifle_tp.cgf";
	case EAmmoPickupType::Pistol:
	default:
		return "Objects/Weapons/pistol/pistol_tp.cgf";
	}
}

int CAmmoPickupComponent::GetAmount() const
{
	if (m_amount > 0)
		return m_amount;

	// Defaults: two clips' worth of rounds
	switch (m_ammoType)
	{
	case EAmmoPickupType::Shotgun:
		return 16;
	case EAmmoPickupType::Rifle:
		return 60;
	case EAmmoPickupType::Pistol:
	default:
		return 18;
	}
}

void CAmmoPickupComponent::ApplyModel()
{
	m_pEntity->LoadGeometry(m_modelSlot, GetModelPath());
}

void CAmmoPickupComponent::ApplyGlow(float intensity)
{
	IRenderNode* pRenderNode = m_pEntity->GetRenderNode(m_modelSlot);
	if (!pRenderNode)
		return;

	if (!m_bGlowEnabled || !m_bAvailable)
	{
		pRenderNode->m_nHUDSilhouettesParam = 0;
		return;
	}

	// HUD silhouette color packed as RGBA (alpha = strength of the glow)
	const auto toByte = [](float value) { return (uint32)int_round(clamp_tpl(value, 0.0f, 1.0f) * 255.0f); };

	pRenderNode->m_nHUDSilhouettesParam =
		(toByte(m_glowColor.r) << 24) |
		(toByte(m_glowColor.g) << 16) |
		(toByte(m_glowColor.b) << 8) |
		toByte(intensity);
}

void CAmmoPickupComponent::SetVisible(bool bVisible)
{
	const uint32 flags = m_pEntity->GetSlotFlags(m_modelSlot);
	m_pEntity->SetSlotFlags(m_modelSlot, bVisible ? (flags | ENTITY_SLOT_RENDER) : (flags & ~ENTITY_SLOT_RENDER));
}

void CAmmoPickupComponent::ResetPickup()
{
	m_bAvailable = true;
	m_respawnTimer = 0.0f;
	m_time = 0.0f;
	m_spinAngle = 0.0f;

	// The spin only rotates the model slot, never the entity, so nothing is changed in the level
	m_pEntity->SetSlotLocalTM(m_modelSlot, Matrix34(IDENTITY));

	SetVisible(true);
	ApplyGlow(m_glowIntensity);
}

void CAmmoPickupComponent::UpdatePickup(float frameTime)
{
	// Only animate and pick up while the game is running (not while editing the level)
	if (gEnv->IsEditing())
		return;

	if (!m_bAvailable)
	{
		if (m_respawnTime > 0.0f)
		{
			m_respawnTimer -= frameTime;
			if (m_respawnTimer <= 0.0f)
			{
				ResetPickup();
			}
		}
		return;
	}

	m_time += frameTime;

	// Spin
	if (m_rotationSpeed != 0.0f)
	{
		m_spinAngle = fmodf(m_spinAngle + DEG2RAD(m_rotationSpeed) * frameTime, gf_PI2);
		m_pEntity->SetSlotLocalTM(m_modelSlot, Matrix34::CreateRotationZ(m_spinAngle));
	}

	// Glow, pulsing between the minimum intensity and the glow intensity when blinking
	if (m_bGlowEnabled && m_bGlowBlink)
	{
		const float pulse = 0.5f + 0.5f * sinf(m_time * gf_PI2 * max(0.0f, m_blinkSpeed));
		ApplyGlow(LERP(m_blinkMinIntensity, m_glowIntensity, pulse));
	}

	// Picking up is decided by the server
	if (!gEnv->bServer)
		return;

	const Vec3 position = m_pEntity->GetWorldPos();
	const float radius = max(0.1f, m_pickupRadius);

	SEntityProximityQuery query;
	query.box = AABB(position - Vec3(radius), position + Vec3(radius));
	gEnv->pEntitySystem->QueryProximity(query);

	for (int i = 0; i < query.nCount; ++i)
	{
		IEntity* pEntity = query.pEntities[i];
		if (pEntity && pEntity->GetComponent<CPlayerComponent>() && TryGiveAmmo(pEntity))
		{
			m_bAvailable = false;
			m_respawnTimer = m_respawnTime;
			SetVisible(false);
			ApplyGlow(0.0f);
			break;
		}
	}
}

bool CAmmoPickupComponent::TryGiveAmmo(IEntity* pPlayerEntity)
{
	CInventoryComponent* pInventory = pPlayerEntity->GetComponent<CInventoryComponent>();
	if (!pInventory)
		return false;

	for (const EntityId itemId : pInventory->m_pItems)
	{
		IEntity* pItem = gEnv->pEntitySystem->GetEntity(itemId);
		if (!pItem)
			continue;

		const bool bMatchingWeapon =
			(m_ammoType == EAmmoPickupType::Pistol && pItem->GetComponent<CPistolBehaviorComponent>()) ||
			(m_ammoType == EAmmoPickupType::Shotgun && pItem->GetComponent<CShotgunBehaviorComponent>()) ||
			(m_ammoType == EAmmoPickupType::Rifle && pItem->GetComponent<CRifleBehaviorComponent>());

		CWeaponComponent* pWeapon = pItem->GetComponent<CWeaponComponent>();
		if (!bMatchingWeapon || !pWeapon)
			continue;

		if (!pWeapon->AddReserveAmmo(GetAmount()))
			return false;

		// Pickup sound for the player who picked it up, played on the player's own audio object
		// (same path as the weapon sounds; the global audio object doesn't play it with SDL Mixer)
		CPlayerComponent* pPlayer = pPlayerEntity->GetComponent<CPlayerComponent>();
		if (pPlayer && pPlayer->IsLocalClient())
		{
			// An empty property (e.g. pickups placed before the default was applied) uses the default sound
			const char* szSound = m_pickupSound.value.empty() ? GetDefaultPickupSound() : m_pickupSound.value.c_str();

			if (IEntityAudioComponent* pAudio = pPlayerEntity->GetOrCreateComponent<IEntityAudioComponent>())
			{
				const bool bPlayed = pAudio->ExecuteTrigger(CryAudio::StringToId(szSound));
				CryLogAlways("[AmmoPickup] Pickup sound '%s' %s", szSound, bPlayed ? "started" : "FAILED to start");
			}
		}
		else
		{
			CryLogAlways("[AmmoPickup] No pickup sound: picked up by a non-local player");
		}

		return true;
	}

	// The player doesn't have that weapon: leave the pickup where it is
	return false;
}
