#pragma once

#include <CrySchematyc/Reflection/TypeDesc.h>
#include <CrySerialization/IArchive.h>

// Firing parameters of a weapon, exposed as a property of each weapon behavior component (Pistol, Shotgun, ...)
// so they can be tuned per weapon in the Schematyc editor.
struct SWeaponFireParams
{
	// Damage dealt by each pellet that hits (a pistol fires 1 pellet, a shotgun several)
	int damage = 10;
	// Raycasts per shot
	int pellets = 1;
	// Half angle of the cone the pellets are randomly spread in, in degrees (0 = perfectly accurate)
	float spreadAngle = 0.0f;
	// Maximum distance a pellet can hit at, in meters
	float range = 150.0f;
	// Impulse applied to physicalized objects hit by each pellet
	float impactImpulse = 30.0f;
	// Size of the bullet hole left by each pellet on surfaces, in meters (0 = no bullet holes)
	float bulletHoleSize = 0.08f;

	SWeaponFireParams() = default;
	SWeaponFireParams(int damage_, int pellets_, float spreadAngle_, float range_, float impactImpulse_, float bulletHoleSize_)
		: damage(damage_), pellets(pellets_), spreadAngle(spreadAngle_), range(range_), impactImpulse(impactImpulse_), bulletHoleSize(bulletHoleSize_)
	{}

	bool operator==(const SWeaponFireParams& other) const
	{
		return damage == other.damage
			&& pellets == other.pellets
			&& spreadAngle == other.spreadAngle
			&& range == other.range
			&& impactImpulse == other.impactImpulse
			&& bulletHoleSize == other.bulletHoleSize;
	}

	void Serialize(Serialization::IArchive& archive)
	{
		archive(damage, "damage", "Damage (per pellet)");
		archive(pellets, "pellets", "Pellets per Shot");
		archive(spreadAngle, "spreadAngle", "Spread Angle (degrees)");
		archive(range, "range", "Range (m)");
		archive(impactImpulse, "impactImpulse", "Impact Impulse");
		archive(bulletHoleSize, "bulletHoleSize", "Bullet Hole Size (m)");
	}

	static void ReflectType(Schematyc::CTypeDesc<SWeaponFireParams>& desc)
	{
		desc.SetGUID("{6D0B3C55-8E3A-4C2F-9B1D-2F7A4E9C1B83}"_cry_guid);
		desc.SetLabel("Weapon Fire Parameters");
		desc.SetDescription("Damage, pellets, spread, range and impact impulse of a weapon shot");
	}
};
