#pragma once

#include <CryEntitySystem/IEntityComponent.h>
#include <CrySchematyc/Reflection/TypeDesc.h>
#include <CrySchematyc/ResourceTypes.h>
#include <CryMath/Cry_Color.h>

// Weapon an ammo pickup gives rounds to
enum class EAmmoPickupType
{
	Pistol,
	Shotgun,
	Rifle
};

inline void ReflectType(Schematyc::CTypeDesc<EAmmoPickupType>& desc)
{
	desc.SetGUID("{9C2E7A41-5B3D-4F18-8E6A-1D4C7B2F9A35}"_cry_guid);
	desc.SetLabel("Ammo Type");
	desc.SetDescription("Weapon the ammo pickup gives rounds to");
	desc.SetDefaultValue(EAmmoPickupType::Pistol);
	desc.AddConstant(EAmmoPickupType::Pistol, "Pistol", "Pistol");
	desc.AddConstant(EAmmoPickupType::Shotgun, "Shotgun", "Shotgun");
	desc.AddConstant(EAmmoPickupType::Rifle, "Rifle", "Assault Rifle");
}

////////////////////////////////////////////////////////
// Ammo pickup: gives reserve ammo to the player's matching weapon when walked over.
// Shown with the weapon's thirdperson model, a spinning animation and a colored glow (HUD silhouette).
////////////////////////////////////////////////////////
class CAmmoPickupComponent final : public IEntityComponent
{
public:
	CAmmoPickupComponent() = default;
	virtual ~CAmmoPickupComponent() = default;

	// IEntityComponent
	virtual void Initialize() override;
	virtual Cry::Entity::EventFlags GetEventMask() const override;
	virtual void ProcessEvent(const SEntityEvent& event) override;
	// ~IEntityComponent

	static void ReflectType(Schematyc::CTypeDesc<CAmmoPickupComponent>& desc)
	{
		desc.SetGUID("{4E8B1F27-6C9A-4D35-A2E1-8F3B5C7D9E14}"_cry_guid);
		desc.SetEditorCategory("Gameplay");
		desc.SetLabel("Ammo Pickup");
		desc.SetDescription("Gives reserve ammo to the player's pistol or shotgun when walked over");
		desc.SetComponentFlags({ IEntityComponent::EFlags::Transform, IEntityComponent::EFlags::Socket, IEntityComponent::EFlags::Attach, IEntityComponent::EFlags::Singleton });

		// Ammo
		desc.AddMember(&CAmmoPickupComponent::m_ammoType, 'type', "AmmoType", "Ammo Type", "Weapon the rounds are for", EAmmoPickupType::Pistol);
		desc.AddMember(&CAmmoPickupComponent::m_amount, 'amnt', "Amount", "Amount", "Rounds added to the reserve (0 = default: 18 for the pistol, 16 for the shotgun, 60 for the rifle)", 0);
		desc.AddMember(&CAmmoPickupComponent::m_pickupRadius, 'rad', "PickupRadius", "Pickup Radius (m)", "Distance the player has to get within to pick it up", 1.0f);
		desc.AddMember(&CAmmoPickupComponent::m_respawnTime, 'resp', "RespawnTime", "Respawn Time (s)", "Seconds before it comes back after being picked up (0 = never)", 0.0f);

		// Look
		desc.AddMember(&CAmmoPickupComponent::m_model, 'modl', "Model", "Model Override", "Leave empty to use the thirdperson model of the weapon", "");
		desc.AddMember(&CAmmoPickupComponent::m_rotationSpeed, 'rots', "RotationSpeed", "Rotation Speed (deg/s)", "Spin speed of the model in game (0 = no spin)", 90.0f);

		// Glow
		desc.AddMember(&CAmmoPickupComponent::m_bGlowEnabled, 'glow', "GlowEnabled", "Glow", "Shows a colored glow (silhouette) around the model", true);
		desc.AddMember(&CAmmoPickupComponent::m_glowColor, 'glcl', "GlowColor", "Glow Color", "Color of the glow", ColorF(1.0f, 1.0f, 1.0f, 1.0f));
		desc.AddMember(&CAmmoPickupComponent::m_glowIntensity, 'glin', "GlowIntensity", "Glow Intensity", "Strength of the glow (0..1)", 1.0f);
		desc.AddMember(&CAmmoPickupComponent::m_bGlowBlink, 'blnk', "GlowBlink", "Glow Blinks", "Makes the glow pulse between the minimum intensity and the glow intensity", false);
		desc.AddMember(&CAmmoPickupComponent::m_blinkSpeed, 'blsp', "BlinkSpeed", "Blink Speed (Hz)", "Pulses per second", 1.0f);
		desc.AddMember(&CAmmoPickupComponent::m_blinkMinIntensity, 'blmn', "BlinkMinIntensity", "Blink Min Intensity", "Glow intensity at the dimmest point of a pulse (0..1)", 0.2f);

		// Sound
		desc.AddMember(&CAmmoPickupComponent::m_pickupSound, 'snd', "PickupSound", "Pickup Sound", "Audio trigger played for the player who picks it up (empty = default: Play_w_global_pickup_weapon_fp)", Schematyc::AudioTriggerName(GetDefaultPickupSound()));
	}

protected:
	void ApplyModel();
	void ApplyGlow(float intensity);
	void SetVisible(bool bVisible);
	void ResetPickup();
	void UpdatePickup(float frameTime);
	bool TryGiveAmmo(IEntity* pPlayerEntity);
	int GetAmount() const;
	const char* GetModelPath() const;

	// Properties
	EAmmoPickupType m_ammoType = EAmmoPickupType::Pistol;
	int m_amount = 0;
	float m_pickupRadius = 1.0f;
	float m_respawnTime = 0.0f;

	Schematyc::GeomFileName m_model;
	float m_rotationSpeed = 90.0f;

	bool m_bGlowEnabled = true;
	ColorF m_glowColor = ColorF(1.0f, 1.0f, 1.0f, 1.0f);
	float m_glowIntensity = 1.0f;
	bool m_bGlowBlink = false;
	float m_blinkSpeed = 1.0f;
	float m_blinkMinIntensity = 0.2f;

	// Initialized here too: the default passed to AddMember isn't applied to audio trigger selector properties
	Schematyc::AudioTriggerName m_pickupSound = Schematyc::AudioTriggerName(GetDefaultPickupSound());

public:
	static const char* GetDefaultPickupSound() { return "Play_w_global_pickup_weapon_fp"; }

	// State
	const int m_modelSlot = 0;
	bool m_bAvailable = true;
	float m_respawnTimer = 0.0f;
	float m_time = 0.0f;
	float m_spinAngle = 0.0f;
};
