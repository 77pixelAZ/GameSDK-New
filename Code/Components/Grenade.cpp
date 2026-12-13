#include "StdAfx.h"
#include "Grenade.h"
#include "Health.h"

#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CryCore/StaticInstanceList.h>
#include <CryPhysics/physinterface.h>
#include <CryParticleSystem/IParticles.h>
#include <CryAudio/IAudioSystem.h>
#include <Cry3DEngine/I3DEngine.h>
#include <Cry3DEngine/IMaterial.h>
#include <Cry3DEngine/ISurfaceType.h>

namespace
{
	static void RegisterGrenadeComponent(Schematyc::IEnvRegistrar& registrar)
	{
		Schematyc::CEnvRegistrationScope scope = registrar.Scope(IEntity::GetEntityScopeGUID());
		{
			scope.Register(SCHEMATYC_MAKE_ENV_COMPONENT(CGrenadeComponent));
		}
	}

	CRY_STATIC_AUTO_REGISTER_FUNCTION(&RegisterGrenadeComponent);

	// Type and name of the surface hit (e.g. "metal mat_metal")
	stack_string GrenadeSurfaceDescription(int surfaceIndex)
	{
		stack_string description;
		if (ISurfaceTypeManager* pSurfaceTypes = gEnv->p3DEngine->GetMaterialManager()->GetSurfaceTypeManager())
		{
			if (ISurfaceType* pSurfaceType = pSurfaceTypes->GetSurfaceType(surfaceIndex, "Grenade"))
			{
				description.Format("%s %s", pSurfaceType->GetType(), pSurfaceType->GetName());
			}
		}
		return description;
	}

	// First keyword found in the surface description, or the fallback
	const char* GrenadeMatchSurface(const char* szSurface, const std::pair<const char*, const char*>* pTable, size_t count, const char* szFallback)
	{
		for (size_t i = 0; i < count; ++i)
		{
			if (CryStringUtils::stristr(szSurface, pTable[i].first))
				return pTable[i].second;
		}
		return szFallback;
	}

	// Surfaces of the Grenade_SCAR explosion effects (Libs/Particles/explosions.xml)
	const std::pair<const char*, const char*> s_grenadeExplosionSurfaces[] =
	{
		{ "water", "water" }, { "metal", "metal" }, { "glass", "glass" }, { "wood", "wood" }, { "tree", "tree" },
		{ "snow", "snow" }, { "ice", "snow" }, { "sand", "sand" }, { "mud", "mud" }, { "rock", "cliff" },
		{ "stone", "cliff" }, { "concrete", "concrete" }, { "soil", "soil" }, { "dirt", "soil" }, { "grass", "soil" },
	};

	// Surfaces of the grenade bounce sounds (Play_p_col_obj_grenade_hit_mat_...)
	const std::pair<const char*, const char*> s_grenadeBounceSurfaces[] =
	{
		{ "water", "water" }, { "wood", "wood" }, { "grass", "grass" }, { "rock", "rock" }, { "stone", "rock" },
		{ "concrete", "rock" }, { "soil", "soil" }, { "dirt", "soil" }, { "mud", "soil" }, { "sand", "soil" },
	};
}

void CGrenadeComponent::Launch(const SWeaponLauncherParams& params, const Vec3& direction, EntityId shooterId)
{
	m_params = params;
	m_shooterId = shooterId;
	m_launchPosition = m_pEntity->GetWorldPos();

	// Model, nose along the flight direction (the particle aligns its y axis with the trajectory)
	if (!params.projectileModel.empty())
	{
		m_pEntity->LoadGeometry(0, params.projectileModel.c_str());
	}
	m_pEntity->SetViewDistRatio(255);

	pe_params_particle particle;
	particle.mass = max(0.01f, params.projectileMass);
	particle.size = 0.02f;
	particle.thickness = 0.02f;
	particle.heading = direction.GetNormalized();
	particle.velocity = max(1.0f, params.muzzleVelocity);
	particle.kAirResistance = 0.0f;
	particle.minBounceVel = 1.5f;
	particle.flags = particle_traceable | particle_no_spin | pef_log_collisions;
	particle.q0 = Quat::CreateRotationVDir(particle.heading);
	IEntity* pShooter = gEnv->pEntitySystem->GetEntity(shooterId);
	particle.pColliderToIgnore = pShooter ? pShooter->GetPhysics() : nullptr;
	particle.gravity = Vec3(0.0f, 0.0f, -9.81f);
	particle.waterGravity = Vec3(0.0f, 0.0f, -4.0f);

	SEntityPhysicalizeParams physParams;
	physParams.type = PE_PARTICLE;
	physParams.mass = particle.mass;
	physParams.pParticle = &particle;
	physParams.nFlagsOR = pef_log_collisions;
	m_pEntity->Physicalize(physParams);

	CryLogAlways("[Grenade] launched from (%.2f %.2f %.2f) at %.0f m/s, physics %s", m_launchPosition.x, m_launchPosition.y, m_launchPosition.z, particle.velocity, m_pEntity->GetPhysics() ? "ok" : "MISSING");
}

Cry::Entity::EventFlags CGrenadeComponent::GetEventMask() const
{
	return Cry::Entity::EEvent::Update | Cry::Entity::EEvent::PhysicsCollision;
}

void CGrenadeComponent::ProcessEvent(const SEntityEvent& event)
{
	if (m_bExploded)
		return;

	if (event.event == Cry::Entity::EEvent::Update)
	{
		m_age += event.fParam[0];
		if (m_age > max(0.5f, m_params.lifetime))
		{
			CryLogAlways("[Grenade] removed after %.1f s without exploding", m_age);
			m_bExploded = true;
			gEnv->pEntitySystem->RemoveEntity(GetEntityId());
		}
		return;
	}

	if (event.event != Cry::Entity::EEvent::PhysicsCollision)
		return;

	const EventPhysCollision* pCollision = reinterpret_cast<const EventPhysCollision*>(event.nParam[0]);
	if (!pCollision)
		return;

	// This entity is one of the two colliders
	const int self = pCollision->pEntity[0] == m_pEntity->GetPhysics() ? 0 : 1;
	const int other = 1 - self;
	const Vec3 normal = self == 0 ? -pCollision->n : pCollision->n;
	const int surfaceIndex = pCollision->idmat[other];

	if (!m_bDud && (pCollision->pt - m_launchPosition).GetLength() >= m_params.armingDistance)
	{
		Explode(pCollision->pt, normal, surfaceIndex);
		return;
	}

	// Too close to the muzzle: the fuze isn't armed, the grenade bounces and stays a dud (like a real 40 mm grenade)
	if (!m_bDud)
		CryLogAlways("[Grenade] hit before the arming distance: dud");
	m_bDud = true;
	if (!m_params.bounceSound.empty() && pCollision->vloc[self].GetLengthSquared() > 4.0f)
	{
		const char* szSurface = GrenadeMatchSurface(GrenadeSurfaceDescription(surfaceIndex).c_str(), s_grenadeBounceSurfaces, CRY_ARRAY_COUNT(s_grenadeBounceSurfaces), "default");
		PlaySound(m_params.bounceSound + szSurface, pCollision->pt);
	}
}

void CGrenadeComponent::PlaySound(const string& trigger, const Vec3& position) const
{
	if (trigger.empty() || !gEnv->pAudioSystem)
		return;

	const CryAudio::SExecuteTriggerData data(CryAudio::StringToId(trigger.c_str()), trigger.c_str(), CryAudio::EOcclusionType::Ignore, CryAudio::CTransformation(position));
	gEnv->pAudioSystem->ExecuteTriggerEx(data);
}

void CGrenadeComponent::Explode(const Vec3& position, const Vec3& normal, int surfaceIndex)
{
	m_bExploded = true;

	// Slightly off the surface, so the occlusion check isn't blocked by the surface itself
	const Vec3 center = position + normal * 0.1f;
	const stack_string surface = GrenadeSurfaceDescription(surfaceIndex);

	if (!m_params.explosionEffect.empty() && gEnv->pParticleManager)
	{
		stack_string effectName;
		effectName.Format("%s.%s", m_params.explosionEffect.c_str(), GrenadeMatchSurface(surface.c_str(), s_grenadeExplosionSurfaces, CRY_ARRAY_COUNT(s_grenadeExplosionSurfaces), "concrete"));
		IParticleEffect* pEffect = gEnv->pParticleManager->FindEffect(effectName.c_str(), "Grenade");
		if (!pEffect)
			pEffect = gEnv->pParticleManager->FindEffect(m_params.explosionEffect.c_str(), "Grenade");
		if (pEffect)
			pEffect->Spawn(ParticleLoc(position, normal, max(0.01f, m_params.explosionEffectScale)));
		else
			CryLogAlways("[Grenade] explosion effect '%s' not found", effectName.c_str());
	}

	PlaySound(m_params.explosionSound, center);

	if (gEnv->bServer && gEnv->pPhysicalWorld)
	{
		const float outer = max(0.1f, m_params.outerRadius);
		const float inner = clamp_tpl(m_params.innerRadius, 0.0f, outer);

		// Pushes physicalized objects, and finds what the blast reaches (exposure 0..1, walls block it)
		pe_explosion explosion;
		explosion.epicenter = center;
		explosion.epicenterImp = center;
		explosion.rmin = max(0.1f, inner);
		explosion.rmax = outer;
		explosion.r = outer;
		explosion.impulsivePressureAtR = max(0.0f, m_params.impulse);
		explosion.nOccRes = 16;
		explosion.nGrow = 2;
		explosion.rminOcc = 0.1f;
		explosion.holeSize = 0.0f;
		explosion.explDir = normal;
		IPhysicalEntity* pSelf = m_pEntity->GetPhysics();
		gEnv->pPhysicalWorld->SimulateExplosion(&explosion, &pSelf, pSelf ? 1 : 0, ent_rigid | ent_sleeping_rigid | ent_living | ent_independent | ent_static);

		// Damage: full within the inner radius, falling to zero at the outer radius, scaled by exposure
		std::vector<EntityId> damaged;
		for (int i = 0; i < explosion.nAffectedEnts; ++i)
		{
			IEntity* pEntity = gEnv->pEntitySystem->GetEntityFromPhysics(explosion.pAffectedEnts[i]);
			CHealthComponent* pHealth = pEntity ? pEntity->GetComponent<CHealthComponent>() : nullptr;
			if (!pHealth || std::find(damaged.begin(), damaged.end(), pEntity->GetId()) != damaged.end())
				continue;

			AABB bounds;
			pEntity->GetWorldBounds(bounds);
			const float distance = max(0.0f, sqrt_tpl(bounds.GetDistanceSqr(center)));
			const float falloff = distance <= inner ? 1.0f : clamp_tpl(1.0f - (distance - inner) / max(0.01f, outer - inner), 0.0f, 1.0f);
			const float exposure = explosion.pAffectedEntsExposure ? clamp_tpl(explosion.pAffectedEntsExposure[i], 0.0f, 1.0f) : 1.0f;
			const int amount = int_round(m_params.damage * falloff * exposure);
			if (amount <= 0)
				continue;

			damaged.push_back(pEntity->GetId());
			pHealth->TakeDamage(amount);
			CryLogAlways("[Grenade] hit %s for %d damage (%.1f m, exposure %.2f)", pEntity->GetName(), amount, distance, exposure);
		}
	}

	CryLogAlways("[Grenade] exploded on '%s' after %.1f m", surface.c_str(), (position - m_launchPosition).GetLength());
	gEnv->pEntitySystem->RemoveEntity(GetEntityId());
}
