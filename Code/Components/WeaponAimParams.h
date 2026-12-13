#pragma once

#include <CryMath/Cry_Vector3.h>
#include <CrySchematyc/Reflection/TypeDesc.h>
#include <CrySerialization/IArchive.h>
#include <CrySerialization/Math.h>

// Aiming down the sights (alt fire held), exposed as a property of the weapon behavior component
// so it can be tuned per weapon in the Schematyc editor. The zoom itself is in the weapon's AltFire graph.
struct SWeaponAimParams
{
	// Brings the sights in front of the eye while aiming (false = the weapon stays where the animation puts it)
	bool alignSights = false;
	// Points the eye looks through, in the space of the firstperson weapon model, in meters:
	// the center of the rear sight (or of the lens of an optic) and the tip of the front sight
	Vec3 rearSight = Vec3(0.0f, 0.0f, 0.0f);
	Vec3 frontSight = Vec3(0.0f, 1.0f, 0.0f);
	// Distance between the eye and the rear sight, in meters
	float eyeDistance = 0.12f;
	// Time to raise the sights to the eye and to lower them, in seconds
	float aimTime = 0.18f;
	// Multipliers applied while aiming
	float spreadMultiplier = 0.3f;
	float recoilMultiplier = 0.7f;
	float kickMultiplier = 0.4f;

	bool operator==(const SWeaponAimParams& other) const
	{
		return alignSights == other.alignSights
			&& rearSight == other.rearSight
			&& frontSight == other.frontSight
			&& eyeDistance == other.eyeDistance
			&& aimTime == other.aimTime
			&& spreadMultiplier == other.spreadMultiplier
			&& recoilMultiplier == other.recoilMultiplier
			&& kickMultiplier == other.kickMultiplier;
	}

	void Serialize(Serialization::IArchive& archive)
	{
		archive(alignSights, "alignSights", "Align Sights to the Eye");
		archive(rearSight, "rearSight", "Rear Sight Position (m)");
		archive(frontSight, "frontSight", "Front Sight Position (m)");
		archive(eyeDistance, "eyeDistance", "Eye Distance (m)");
		archive(aimTime, "aimTime", "Aim Time (s)");
		archive(spreadMultiplier, "spreadMultiplier", "Spread Multiplier");
		archive(recoilMultiplier, "recoilMultiplier", "Recoil Multiplier");
		archive(kickMultiplier, "kickMultiplier", "Weapon Kick Multiplier");
	}

	static void ReflectType(Schematyc::CTypeDesc<SWeaponAimParams>& desc)
	{
		desc.SetGUID("{91D7A4E2-3C5B-4F08-A6E9-5B2D8C7F1A34}"_cry_guid);
		desc.SetLabel("Weapon Aim Parameters");
		desc.SetDescription("Sight position, timing and accuracy of a weapon while aiming");
	}
};
