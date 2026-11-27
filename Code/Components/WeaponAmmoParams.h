#pragma once

#include <CrySchematyc/Reflection/TypeDesc.h>
#include <CrySerialization/IArchive.h>

// Ammo parameters of a weapon, exposed as a property of each weapon behavior component (Pistol, Shotgun, Rifle, ...)
// so they can be tuned per weapon in the Schematyc editor.
struct SWeaponAmmoParams
{
	// Rounds in a full clip (0 = the weapon doesn't use ammo, unlimited)
	int clipSize = 0;
	// Rounds in reserve when the weapon is spawned
	int startingReserve = 0;
	// Reloads one round at a time (begin_reload, reload_shell per round, exit_reload fragments), e.g. a pump shotgun.
	// Firing with rounds in the clip interrupts this kind of reload.
	bool reloadOneRoundAtATime = false;
	// One round at a time reload: if a reload animation never starts or never ends (e.g. missing fragment),
	// move on to the next step after this many seconds so the weapon doesn't get stuck
	float reloadStepTimeout = 3.0f;

	SWeaponAmmoParams() = default;
	SWeaponAmmoParams(int clipSize_, int startingReserve_, bool reloadOneRoundAtATime_ = false)
		: clipSize(clipSize_), startingReserve(startingReserve_), reloadOneRoundAtATime(reloadOneRoundAtATime_)
	{}

	bool operator==(const SWeaponAmmoParams& other) const
	{
		return clipSize == other.clipSize
			&& startingReserve == other.startingReserve
			&& reloadOneRoundAtATime == other.reloadOneRoundAtATime
			&& reloadStepTimeout == other.reloadStepTimeout;
	}

	void Serialize(Serialization::IArchive& archive)
	{
		archive(clipSize, "clipSize", "Clip Size (0 = unlimited)");
		archive(startingReserve, "startingReserve", "Starting Reserve");
		archive(reloadOneRoundAtATime, "reloadOneRoundAtATime", "Reload One Round at a Time");
		archive(reloadStepTimeout, "reloadStepTimeout", "Reload Step Timeout (s)");
	}

	static void ReflectType(Schematyc::CTypeDesc<SWeaponAmmoParams>& desc)
	{
		desc.SetGUID("{2C8E5F19-7A43-4B6D-8E2F-1D9C3A5B7E60}"_cry_guid);
		desc.SetLabel("Weapon Ammo Parameters");
		desc.SetDescription("Clip size, starting reserve and reload style of a weapon");
	}
};
