#pragma once

#include <CryMath/Cry_Vector3.h>
#include <CrySchematyc/Reflection/TypeDesc.h>
#include <CrySerialization/IArchive.h>
#include <CrySerialization/Math.h>
#include <CrySerialization/STL.h>
#include <CrySerialization/Decorators/ResourcesAudio.h>

// Underbarrel grenade launcher (e.g. the M203 of the M4), fired with its own key. Exposed as a property of the
// weapon behavior component so every value can be tuned per weapon in the Schematyc editor.
struct SWeaponLauncherParams
{
	bool enabled = false;
	// Grenades in the launcher when the weapon is spawned (an M203 holds 1) and grenades carried in reserve
	int capacity = 1;
	int startingReserve = 0;
	// Muzzle of the launcher in the space of the weapon model, in meters (the grenade starts here)
	Vec3 muzzle = Vec3(0.0f, 0.5f, -0.05f);
	// Projectile
	string projectileModel = "objects/weapons/m4/grenade_40mm.cgf";
	float muzzleVelocity = 76.0f;
	float projectileMass = 0.23f;
	// The grenade explodes on impact only after this distance (in meters); before that it bounces and stays a dud.
	// 0 explodes on any impact (Half-Life style); a real 40 mm grenade arms after 14-27 m
	float armingDistance = 0.0f;
	// Seconds before a dud or a grenade that never hits anything disappears
	float lifetime = 8.0f;
	// Explosion: damage at the center, full damage within the inner radius, none beyond the outer radius
	int damage = 150;
	float innerRadius = 1.5f;
	float outerRadius = 7.0f;
	// Push given to physicalized objects at the outer radius
	float impulse = 300.0f;
	// Particle effect name without the surface: ".concrete", ".soil", ".water"... is added for the surface hit
	string explosionEffect = "explosions.Grenade_SCAR";
	float explosionEffectScale = 1.0f;
	string explosionSound = "Play_p_pfx_expl_grenade";
	// Sound of a dud hitting a surface, without the surface: "default", "rock", "soil"... is added
	string bounceSound = "Play_p_col_obj_grenade_hit_mat_";
	string fireSound1P = "Play_w_shotgun_fire_fp";
	string fireSound3P = "Play_w_shotgun_fire_3p";
	// Recoil of the view and kick of the weapon model (the launcher has no fire animation)
	float recoilPitch = 3.5f;
	float kickBack = 0.07f;
	float kickUp = 7.0f;
	float kickRoll = 3.0f;
	float kickFrequency = 2.5f;
	float kickDamping = 0.55f;
	// Reload: firstperson fragment, and how long to wait at most for it to end
	string reloadFragment = "reload_gl";
	float reloadTimeout = 4.0f;
	// Reloads by itself after firing when there are grenades in reserve
	bool autoReload = true;

	bool operator==(const SWeaponLauncherParams& o) const
	{
		return enabled == o.enabled && capacity == o.capacity && startingReserve == o.startingReserve && muzzle == o.muzzle
			&& projectileModel == o.projectileModel && muzzleVelocity == o.muzzleVelocity && projectileMass == o.projectileMass
			&& armingDistance == o.armingDistance && lifetime == o.lifetime && damage == o.damage && innerRadius == o.innerRadius
			&& outerRadius == o.outerRadius && impulse == o.impulse && explosionEffect == o.explosionEffect
			&& explosionEffectScale == o.explosionEffectScale && explosionSound == o.explosionSound && bounceSound == o.bounceSound
			&& fireSound1P == o.fireSound1P && fireSound3P == o.fireSound3P && recoilPitch == o.recoilPitch && kickBack == o.kickBack
			&& kickUp == o.kickUp && kickRoll == o.kickRoll && kickFrequency == o.kickFrequency && kickDamping == o.kickDamping
			&& reloadFragment == o.reloadFragment && reloadTimeout == o.reloadTimeout && autoReload == o.autoReload;
	}

	void Serialize(Serialization::IArchive& archive)
	{
		archive(enabled, "enabled", "Enabled");
		archive(capacity, "capacity", "Capacity");
		archive(startingReserve, "startingReserve", "Starting Reserve");
		archive(muzzle, "muzzle", "Muzzle Position (m)");
		archive(projectileModel, "projectileModel", "Projectile Model");
		archive(muzzleVelocity, "muzzleVelocity", "Muzzle Velocity (m/s)");
		archive(projectileMass, "projectileMass", "Projectile Mass (kg)");
		archive(armingDistance, "armingDistance", "Arming Distance (m)");
		archive(lifetime, "lifetime", "Lifetime (s)");
		archive(damage, "damage", "Damage");
		archive(innerRadius, "innerRadius", "Full Damage Radius (m)");
		archive(outerRadius, "outerRadius", "Damage Radius (m)");
		archive(impulse, "impulse", "Impulse");
		archive(explosionEffect, "explosionEffect", "Explosion Effect (PFX1, + .surface)");
		archive(explosionEffectScale, "explosionEffectScale", "Explosion Effect Scale");
		archive(Serialization::AudioTrigger(explosionSound), "explosionSound", "Explosion Sound");
		archive(bounceSound, "bounceSound", "Bounce Sound (+ surface)");
		archive(Serialization::AudioTrigger(fireSound1P), "fireSound1P", "Fire Sound 1P");
		archive(Serialization::AudioTrigger(fireSound3P), "fireSound3P", "Fire Sound 3P");
		archive(recoilPitch, "recoilPitch", "Recoil Up (degrees)");
		archive(kickBack, "kickBack", "Weapon Kick Back (m)");
		archive(kickUp, "kickUp", "Weapon Kick Up (degrees)");
		archive(kickRoll, "kickRoll", "Weapon Kick Roll (degrees)");
		archive(kickFrequency, "kickFrequency", "Weapon Kick Oscillations per Second");
		archive(kickDamping, "kickDamping", "Weapon Kick Damping (1 = no oscillation)");
		archive(reloadFragment, "reloadFragment", "Reload Fragment (1P)");
		archive(reloadTimeout, "reloadTimeout", "Reload Timeout (s)");
		archive(autoReload, "autoReload", "Reload After Firing");
	}

	static void ReflectType(Schematyc::CTypeDesc<SWeaponLauncherParams>& desc)
	{
		desc.SetGUID("{4E2B7C91-0D63-4A8F-B15E-93C6A2D47F08}"_cry_guid);
		desc.SetLabel("Weapon Launcher Parameters");
		desc.SetDescription("Underbarrel grenade launcher of a weapon: ammo, projectile, explosion, sounds and kick");
	}
};
