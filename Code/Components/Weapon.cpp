#include "Weapon.h"
#include "WeaponBehavior.h"
#include "Health.h"
#include "GameCVars.h"
#include <DefaultComponents/Input/InputComponent.h>
#include <CryGame/IGameFramework.h>
#include <CryMath/Random.h>
#include <Cry3DEngine/I3DEngine.h>
#include <Cry3DEngine/IMaterial.h>
#include <Cry3DEngine/ISurfaceType.h>
#include <Cry3DEngine/CryEngineDecalInfo.h>
#include <CryString/CryStringUtils.h>
#include <CryPhysics/IPhysics.h>
#include <CryParticleSystem/IParticles.h>
#include <CryAudio/IAudioSystem.h>

namespace
{
	static void RegisterWeaponComponent(Schematyc::IEnvRegistrar& registrar)
	{
		Schematyc::CEnvRegistrationScope scope = registrar.Scope(IEntity::GetEntityScopeGUID());
		{
			Schematyc::CEnvRegistrationScope componentScope = scope.Register(SCHEMATYC_MAKE_ENV_COMPONENT(CWeaponComponent));

			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CWeaponComponent::SetMesh, "{92A2650A-0917-45D0-AAB1-50180C4FACD7}"_cry_guid, "SetMesh");
				pFunction->BindInput(1, 'fpth', "FilePath", "Mesh File Path");
				pFunction->SetFlags({ Schematyc::EEnvFunctionFlags::Construction });
				componentScope.Register(pFunction);
			}
			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CWeaponComponent::SetAnimationMesh, "{029F2E59-04B7-4388-864D-C5F1B84217AA}"_cry_guid, "SetAnimatedMesh");
				pFunction->BindInput(1, 'fpth', "FilePath", "Animation Mesh File Path");
				pFunction->SetFlags({ Schematyc::EEnvFunctionFlags::Construction });
				componentScope.Register(pFunction);
			}
			/*{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CWeaponComponent::SetMeshTransform, "{BEB132ED-EC95-49C3-9D07-931F509DF270}"_cry_guid, "SetMeshTransform");
				pFunction->BindInput(1, 'tr', "Transform", "Transform");
				pFunction->SetFlags({ Schematyc::EEnvFunctionFlags::Construction });
				componentScope.Register(pFunction);
			}*/
			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CWeaponComponent::SetAnimationDatabase, "{9B3D2F78-4B00-438C-830D-7626E471554F}"_cry_guid, "SetAnimationDatabase");
				pFunction->BindInput(1, 'fpth', "FilePath", "Animation Database File Path");
				pFunction->SetFlags({ Schematyc::EEnvFunctionFlags::Construction });
				componentScope.Register(pFunction);
			}

			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CWeaponComponent::SetDisplayName, "{E12F467B-7380-4EAA-A642-0300462643B2}"_cry_guid, "SetDisplayName");
				pFunction->BindInput(1, 'name', "Name", "Name");
				pFunction->SetFlags({ Schematyc::EEnvFunctionFlags::Construction });
				componentScope.Register(pFunction);
			}
			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CWeaponComponent::SetWeaponType, "{3B1864EC-427A-4E58-B5A1-C6ADB3540746}"_cry_guid, "SetWeaponType");
				pFunction->BindInput(1, 'name', "Name", "Name");
				pFunction->SetFlags({ Schematyc::EEnvFunctionFlags::Construction });
				componentScope.Register(pFunction);
			}
			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CWeaponComponent::SetAnimationCodeName, "{BBEB37A5-138A-44FB-B86F-BBE7DF6EFCB2}"_cry_guid, "SetAnimationCodeName");
				pFunction->BindInput(1, 'name', "Name", "Name");
				pFunction->SetFlags({ Schematyc::EEnvFunctionFlags::Construction });
				componentScope.Register(pFunction);
			}

			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CWeaponComponent::QueueFragmentOnScopes, "{2AF3E2BA-93E9-423C-A6C9-73909BF9CDF6}"_cry_guid, "QueueFragmentOnScopes");
				pFunction->BindInput(1, 'frag', "Fragment Name");
				pFunction->BindInput(2, 'tru', "Override Previous Fragment");
				pFunction->SetFlags({ Schematyc::EEnvFunctionFlags::Construction });
				componentScope.Register(pFunction);
			}

			/*{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CWeaponComponent::DoMuzzleFlash, "{4D2028AA-EA82-4E14-B615-5D61B4AEB4E7}"_cry_guid, "DoMuzzleFlash");
				componentScope.Register(pFunction);
			}*/
			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CWeaponComponent::DoLegacyPFX1MuzzleFlash, "{470B8312-2FA5-4981-8CC4-0DABBCB8D9B8}"_cry_guid, "DoLegacyPFX1MuzzleFlash");
				componentScope.Register(pFunction);
			}

			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CWeaponComponent::SetMuzzleFlashOffset3P, "{0B235A0D-D65B-4319-A978-0C8B4E9A3E46}"_cry_guid, "SetMuzzleFlashOffset3P");
				pFunction->BindInput(1, 'tran', "Transform", "Transform");
				pFunction->SetFlags({ Schematyc::EEnvFunctionFlags::Construction });
				componentScope.Register(pFunction);
			}

			componentScope.Register(SCHEMATYC_MAKE_ENV_SIGNAL(CWeaponComponent::SEquip));
			componentScope.Register(SCHEMATYC_MAKE_ENV_SIGNAL(CWeaponComponent::SHolster));

			componentScope.Register(SCHEMATYC_MAKE_ENV_SIGNAL(CWeaponComponent::SReload));

			componentScope.Register(SCHEMATYC_MAKE_ENV_SIGNAL(CWeaponComponent::SStartFire));
			componentScope.Register(SCHEMATYC_MAKE_ENV_SIGNAL(CWeaponComponent::SStopFire));

			componentScope.Register(SCHEMATYC_MAKE_ENV_SIGNAL(CWeaponComponent::SStartAltFire));
			componentScope.Register(SCHEMATYC_MAKE_ENV_SIGNAL(CWeaponComponent::SStopAltFire));
		}
	}

	CRY_STATIC_AUTO_REGISTER_FUNCTION(&RegisterWeaponComponent);
}

CWeaponComponent::CWeaponComponent() 
{

}

CWeaponComponent::~CWeaponComponent() 
{
}

static void ReflectType(Schematyc::CTypeDesc<CWeaponComponent::SHolster>& desc)
{
	desc.SetGUID("{BCF9AA3F-8FD1-4F8C-A66B-B73C6E23F19B}"_cry_guid);
	desc.SetLabel("Holster");
}

static void ReflectType(Schematyc::CTypeDesc<CWeaponComponent::SEquip>& desc)
{
	desc.SetGUID("{5F201F39-B6FE-434B-80A6-ED38896781DE}"_cry_guid);
	desc.SetLabel("Equip");
}

static void ReflectType(Schematyc::CTypeDesc<CWeaponComponent::SReload>& desc)
{
	desc.SetGUID("{79BA51DD-BE6E-4DD7-9E1D-7D46A6BDACD7}"_cry_guid);
	desc.SetLabel("Reload");
}

static void ReflectType(Schematyc::CTypeDesc<CWeaponComponent::SStartFire>& desc)
{
	desc.SetGUID("{2116C7EC-CBCA-46A9-A4D9-68EB37DFEF15}"_cry_guid);
	desc.SetLabel("Start Fire");
}
static void ReflectType(Schematyc::CTypeDesc<CWeaponComponent::SStopFire>& desc)
{
	desc.SetGUID("{0D1BA24E-E29D-4B4F-AA3B-1043E6CE6430}"_cry_guid);
	desc.SetLabel("Stop Fire");
}

static void ReflectType(Schematyc::CTypeDesc<CWeaponComponent::SStartAltFire>& desc)
{
	desc.SetGUID("{13C1835A-29CD-4E9A-BCCD-537ED14C3B68}"_cry_guid);
	desc.SetLabel("Start AltFire");
}
static void ReflectType(Schematyc::CTypeDesc<CWeaponComponent::SStopAltFire>& desc)
{
	desc.SetGUID("{51F0A319-4A79-4D9B-96ED-B8DD1C2EB365}"_cry_guid);
	desc.SetLabel("Stop AltFire");
}

void CWeaponComponent::Initialize()
{
	m_pMeshComponent = m_pEntity->GetOrCreateComponent<Cry::DefaultComponents::CStaticMeshComponent>();
	m_pAnimationComponent = m_pEntity->GetOrCreateComponent<Cry::DefaultComponents::CAdvancedAnimationComponent>();
	m_pItemComponent = m_pEntity->GetOrCreateComponent<CItemComponent>();

	// The legacy PFX1 muzzle flash emitters are created on the first shot (UpdateMuzzleFlashEmitters),
	// from the Muzzle Flash 1P/3P properties of the weapon's Fire group
}

void CWeaponComponent::UpdateMuzzleFlashEmitter(const string& effectName, string& currentEffectName, int& slot, IParticleEmitter*& pEmitter)
{
	if (effectName == currentEffectName && (pEmitter || effectName.empty()))
		return;

	// Effect changed (or first shot): drop the old emitter and load the new one
	if (slot >= 0)
	{
		m_pEntity->FreeSlot(slot);
	}
	slot = -1;
	pEmitter = nullptr;
	currentEffectName = effectName;

	if (effectName.empty() || !gEnv->pParticleManager)
		return;

	if (IParticleEffect* pEffect = gEnv->pParticleManager->FindEffect(effectName.c_str(), "WeaponMuzzleFlash"))
	{
		slot = m_pEntity->LoadParticleEmitter(-1, pEffect);
		pEmitter = m_pEntity->GetParticleEmitter(slot);
		if (pEmitter)
		{
			pEmitter->SetEffect(pEffect);
		}
	}
	else
	{
		CryLogAlways("[Weapon] %s: muzzle flash effect '%s' not found", m_pDisplayName.c_str(), effectName.c_str());
	}
}

void CWeaponComponent::UpdateMuzzleFlashEmitters()
{
	const auto* pBehaviorComponent = m_pEntity->GetComponent<CWeaponBehaviorComponent>();
	const SWeaponFireParams params = pBehaviorComponent ? pBehaviorComponent->GetFireParams() : SWeaponFireParams();

	UpdateMuzzleFlashEmitter(params.muzzleFlash1P, m_muzzleFlashEffect1P, m_muzzleFlashSlot1P, m_pPFX1MuzzleFlashEmitter1P);
	UpdateMuzzleFlashEmitter(params.muzzleFlash3P, m_muzzleFlashEffect3P, m_muzzleFlashSlot3P, m_pPFX1MuzzleFlashEmitter3P);
}

Cry::Entity::EventFlags CWeaponComponent::GetEventMask() const 
{
	return
		Cry::Entity::EEvent::TimerExpired |
		Cry::Entity::EEvent::Update |
		Cry::Entity::EEvent::Reset |
		Cry::Entity::EEvent::Remove;
}

void CWeaponComponent::ProcessEvent(const SEntityEvent& event) 
{
	switch (event.event)
	{
	case Cry::Entity::EEvent::Update:
	{
		// The clip is refilled once the reload animation is over
		if (m_bReloadPending && !IsActionActive(EWeaponActionType::Reload))
		{
			FinishReload();
		}

		if (m_roundReloadState != ERoundReloadState::None)
		{
			UpdateRoundReload(event.fParam[0]);
		}

		m_timeSinceLastShot += event.fParam[0];

		// Automatic fire while the trigger is held, for the weapon in hand
		if (m_bTriggerHeld && !m_pEntity->IsHidden() && GetOwnerPlayer())
		{
			const auto* pAutoBehavior = m_pEntity->GetComponent<CWeaponBehaviorComponent>();
			if (pAutoBehavior && pAutoBehavior->GetFireParams().automatic)
			{
				// At a low frame rate more than one shot is due in a frame
				const int maxShotsPerFrame = 5;
				for (int i = 0; i < maxShotsPerFrame && TryFire(false); ++i) {}
				// After a long pause (e.g. loading) the missed shots are dropped
				const float fireRate = pAutoBehavior->GetFireParams().fireRate;
				if (m_bBurstShotFired && fireRate > 0.0f)
				{
					m_timeSinceLastShot = min(m_timeSinceLastShot, 2.0f * 60.0f / fireRate);
				}
			}
		}

		UpdateBurstSound();
		UpdateLauncher(event.fParam[0]);

		if (g_pGameCVars && g_pGameCVars->g_weaponAlwaysAim && !m_bAltFireHeld && !m_pEntity->IsHidden() && GetOwnerPlayer())
		{
			StartAltFire();
		}

		// Lower the sights to reload, raise them again afterwards
		if (m_bAltFireHeld && m_bAiming == IsReloading())
		{
			SetAiming(!IsReloading());
		}

		// Automatic reload when the clip is empty: only for the weapon in hand (hidden = stowed in the inventory),
		// once the last shot's fire animation has finished so it isn't cut. Weapons with a fixed fire rate can have a
		// looping fire animation that never finishes: for those a short pause after the last shot is enough
		if (UsesAmmo() && m_clipAmmo <= 0 && m_reserveAmmo > 0 && !IsReloading()
			&& !m_pEntity->IsHidden() && GetOwnerPlayer() && !IsLastShotPlaying())
		{
			if (Reload())
			{
				LogAmmo("auto reload");
			}
		}
	}
	break;
	case Cry::Entity::EEvent::TimerExpired:
	{
		switch (event.nParam[0])
		{
		case 1:
		{

		}
		break;
		}
	}
	break;
	case Cry::Entity::EEvent::Remove:
	{
		// Remove the Audio context from the weapon
		IMannequin &mannequinSys = gEnv->pGameFramework->GetMannequinInterface();
		IAnimationDatabaseManager& animationDatabaseManager = mannequinSys.GetAnimationDatabaseManager();

		const SControllerDef* pControllerDef = animationDatabaseManager.LoadControllerDef(m_pAnimationComponent->GetControllerDefinitionFile());
		const TagID scopeContextSound = pControllerDef->m_scopeContexts.Find("Audio");

		if (m_pAnimationComponent)
		{
			if (IActionController* pActionController = m_pAnimationComponent->GetActionController())
			{
				pActionController->ClearScopeContext(scopeContextSound);
			}
		}
	}
	break;
	}
}

void CWeaponComponent::QueueFragmentOnScopes(Schematyc::CSharedString fragment, bool trumpPreviousFragment)
{
	if (!m_pAnimationComponent || !m_pAnimationComponent->GetCharacter())
		return;

	if (trumpPreviousFragment)
	{
		m_pWeaponPriority++;
	}

	if (m_pWeaponAction) 
	{ 
		m_pWeaponAction->Stop(); 
	}

	TagState fragTags;
	if (const CTagDefinition* pFragTagDef = m_pAnimationComponent->GetActionController()->GetTagDefinition(m_pAnimationComponent->GetFragmentId(fragment.c_str())))
	{
		pFragTagDef->Set(fragTags, pFragTagDef->Find("first"), true);
	}

	m_pWeaponAction = new TAction<SAnimationContext>(m_pWeaponPriority, m_pAnimationComponent->GetFragmentId(fragment.c_str()), fragTags, 0U, EPlayerScopes::Scope_10, 0U);
	if (stricmp(fragment.c_str(), "fire") == 0)
		m_weaponActionType = EWeaponActionType::Fire;
	else if (stricmp(fragment.c_str(), "reload") == 0)
		m_weaponActionType = EWeaponActionType::Reload;
	else
		m_weaponActionType = EWeaponActionType::Other;

	m_pAnimationComponent->QueueCustomFragment(*m_pWeaponAction);
}

void CWeaponComponent::DoMuzzleFlash(Schematyc::ParticleEffectName effectName)
{
	/*if (m_pPFX2MuzzleFlashComponent1P)
	{
		m_pPFX2MuzzleFlashComponent1P->SetEffectName(effectName.value);
		m_pPFX2MuzzleFlashComponent1P->LoadEffect(true);
	}
	if (m_pPFX2MuzzleFlashComponent3P)
	{
		m_pPFX2MuzzleFlashComponent3P->SetEffectName(effectName.value);
		m_pPFX2MuzzleFlashComponent3P->LoadEffect(true);
	}*/
}

void CWeaponComponent::DoLegacyPFX1MuzzleFlash()
{
	UpdateMuzzleFlashEmitters();

	if (IEntity* pOwner = gEnv->pEntitySystem->GetEntity((EntityId)m_pItemComponent->GetOwner()))
	{
		if (auto* pPlayerComponent = pOwner->GetComponent<CPlayerComponent>())
		{
			if (pPlayerComponent->IsLocalClient() && !pPlayerComponent->m_bIsThirdPersonCamera)
			{
				if (m_pAnimationComponent)
				{
					if (ICharacterInstance* pCharInstance = m_pAnimationComponent->GetCharacter())
					{
						if (IAttachmentManager* pAttachmentMgr = pCharInstance->GetIAttachmentManager())
						{
							if (IAttachment* pMuzzleAttachment = pAttachmentMgr->GetInterfaceByName(MuzzleFlashAttachment1P.c_str()))
							{
								if (m_pPFX1MuzzleFlashEmitter1P)
								{
									QuatTS muzzleTM = pMuzzleAttachment->GetAttWorldAbsolute();

									m_pPFX1MuzzleFlashEmitter1P->EmitParticle(nullptr, nullptr, &muzzleTM);
								}
							}
						}
					}
				}
			}
			else if (m_pPFX1MuzzleFlashEmitter3P)
			{
				Matrix34 offsetTM = MuzzleFlashOffset3P.ToMatrix34();
				Matrix34 muzzleFlashTM = m_pEntity->GetWorldTM() * offsetTM;

				QuatTS location(muzzleFlashTM);
				
				m_pPFX1MuzzleFlashEmitter3P->EmitParticle(nullptr, nullptr, &location);
			}
		}
	}
}

void CWeaponComponent::AttachToHand()
{
	// Switch to the active weapon now
	// TODO: Make this work with inventory component
	if (IEntity* pOwner = gEnv->pEntitySystem->GetEntity((EntityId)m_pItemComponent->GetOwner()))
	{
		if (auto* pPlayerComponent = pOwner->GetComponent<CPlayerComponent>())
		{
			// For firstperson character, attach a proxy CDF or CGF, depending on what weapon model it is
			if (ICharacterInstance* pCharInstance = pPlayerComponent->m_pAnimationComponent1P->GetCharacter())
			{
				if (IAttachmentManager* pAttachmentMgr = pCharInstance->GetIAttachmentManager())
				{
					if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName("weapon"))
						pAttachment->ClearBinding();

					// First try to attach the dynamic weapon model (CDF), if not then try attaching the static weapon model (CGF) instead
					if (ICharacterInstance* pCharacter = m_pEntity->GetComponent<Cry::DefaultComponents::CAdvancedAnimationComponent>()->GetCharacter())
					{
						CSKELAttachment* pSKELAttachment = new CSKELAttachment();
						pSKELAttachment->m_pCharInstance = pCharacter;

							if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName("weapon"))
								pAttachment->AddBinding(pSKELAttachment);
					}
					else if (IStatObj* pStatObj = gEnv->p3DEngine->LoadStatObj(m_pEntity->GetComponent<Cry::DefaultComponents::CStaticMeshComponent>()->GetFilePath()))
					{
						CCGFAttachment* pCGFAttachment = new CCGFAttachment();
						pCGFAttachment->pObj = pStatObj;

						if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName("weapon"))
							pAttachment->AddBinding(pCGFAttachment);
					}
				}
			}

			// For thirdperson character, attach the actual weapon entity so sounds can play properly
			if (ICharacterInstance* pCharInstance = pPlayerComponent->m_pAnimationComponent3P->GetCharacter())
			{
				if (IAttachmentManager* pAttachmentMgr = pCharInstance->GetIAttachmentManager())
				{
					if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName("weapon"))
						pAttachment->ClearBinding();

					CEntityAttachment* pEntityAttachment = new CEntityAttachment();
					pEntityAttachment->SetEntityId(GetEntityId());

					if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName("weapon"))
						pAttachment->AddBinding(pEntityAttachment);
				}
			}

			// Set the 3P weapon mesh to shadows only based on player thirdperson camera parameter
			if (IEntity* pOwner = gEnv->pEntitySystem->GetEntity((EntityId)m_pItemComponent->GetOwner()))
			{
				if (auto* pPlayerComponent = pOwner->GetComponent<CPlayerComponent>())
				{
					if (pPlayerComponent->IsLocalClient())
					{
						SetShadowsOnly(!pPlayerComponent->m_bIsThirdPersonCamera);
					}
				}
			}

			if (m_pAnimationComponent)
			{
				if (m_pAnimationComponent->GetCharacter())
				{
					// Detach weapon CDF from this entity because it's now attached to the player's firstperson arms
					m_pEntity->SetCharacter(nullptr, m_pAnimationComponent->GetEntitySlotId(), false);

					// Add the Audio context to the weapon
					IMannequin &mannequinSys = gEnv->pGameFramework->GetMannequinInterface();
					IAnimationDatabaseManager& animationDatabaseManager = mannequinSys.GetAnimationDatabaseManager();

					const SControllerDef* pControllerDef = animationDatabaseManager.LoadControllerDef(m_pAnimationComponent->GetControllerDefinitionFile());

					const IAnimationDatabase* pSoundDatabase = animationDatabaseManager.Load("Animations/Mannequin/ADB/playerSounds.adb");
					const TagID scopeContextSound = pControllerDef->m_scopeContexts.Find("Audio");

					m_pAnimationComponent->GetActionController()->SetScopeContext(scopeContextSound, *GetEntity(), m_pAnimationComponent->GetCharacter(), pSoundDatabase);
				}
			}
		}
	}
}

void CWeaponComponent::AttachToBack()
{
	// Attach weapon to the playermodel's back
	// TODO: Implement this
}

void CWeaponComponent::HideOtherInventoryWeapons()
{
	CPlayerComponent* pOwner = GetOwnerPlayer();
	CInventoryComponent* pInventory = pOwner ? pOwner->GetEntity()->GetComponent<CInventoryComponent>() : nullptr;

	if (!pInventory)
		return;

	for (const EntityId itemId : pInventory->m_pItems)
	{
		if (itemId == GetEntityId())
			continue;

		IEntity* pItem = gEnv->pEntitySystem->GetEntity(itemId);
		if (pItem && pItem->GetComponent<CWeaponComponent>())
		{
			// A weapon switched away from mid reload must not finish that reload while stowed
			pItem->GetComponent<CWeaponComponent>()->CancelReload();
			pItem->Hide(true);
		}
	}
}

void CWeaponComponent::CancelReload()
{
	// Also releases the trigger: a stowed weapon must not keep firing
	m_bTriggerHeld = false;
	m_bReloadPending = false;
	StopRoundReload(false);
	StopBurstSound();
	StopLauncherReload(false);
	m_bAltFireHeld = false;
	SetAiming(false);
}

void CWeaponComponent::AttachToNone()
{
	if (IEntity* pOwner = gEnv->pEntitySystem->GetEntity((EntityId)m_pItemComponent->GetOwner()))
	{
		if (auto* pPlayerComponent = pOwner->GetComponent<CPlayerComponent>())
		{
			if (ICharacterInstance* pCharInstance = pPlayerComponent->m_pAnimationComponent1P->GetCharacter())
			{
				if (IAttachmentManager* pAttachmentMgr = pCharInstance->GetIAttachmentManager())
				{
					if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName("weapon"))
						pAttachment->ClearBinding();
				}
			}

			if (ICharacterInstance* pCharInstance = pPlayerComponent->m_pAnimationComponent3P->GetCharacter())
			{
				if (IAttachmentManager* pAttachmentMgr = pCharInstance->GetIAttachmentManager())
				{
					if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName("weapon"))
						pAttachment->ClearBinding();
				}
			}
		}
	}

	// Not in the hands anymore: hide it instead of leaving it floating in the world
	CancelReload();
	m_pEntity->Hide(true);
}

void CWeaponComponent::Equip()
{
	if (!m_pEntity)
		return;

	// Only the weapon in hand is visible: weapons in the inventory are hidden, otherwise their models
	// stay in the world where they were spawned or last held (e.g. a floating firstperson model in the camera)
	m_pEntity->Hide(false);
	HideOtherInventoryWeapons();

	AttachToHand();

	InitializeAmmo();

	if (auto* pBehaviorComponent = m_pEntity->GetComponent<CWeaponBehaviorComponent>())
	{
		pBehaviorComponent->Equip();
	}
	if (Schematyc::IObject* const pSchematycObject = m_pEntity->GetSchematycObject())
	{
		pSchematycObject->ProcessSignal(SEquip(), GetGUID());
	}
}
void CWeaponComponent::Holster()
{
	if (!m_pEntity)
		return;

	// Holstering cancels a reload in progress (the clip isn't refilled) and releases the trigger
	m_bTriggerHeld = false;
	m_bReloadPending = false;
	StopRoundReload(false);
	StopBurstSound();
	StopLauncherReload(false);
	m_bAltFireHeld = false;
	SetAiming(false);

	if (auto* pBehaviorComponent = m_pEntity->GetComponent<CWeaponBehaviorComponent>())
	{
		pBehaviorComponent->Holster();
	}
	if (Schematyc::IObject* const pSchematycObject = m_pEntity->GetSchematycObject())
	{
		pSchematycObject->ProcessSignal(SHolster(), GetGUID());
	}
}

void CWeaponComponent::InitializeAmmo()
{
	if (m_bAmmoInitialized || !m_pEntity)
		return;

	if (auto* pBehaviorComponent = m_pEntity->GetComponent<CWeaponBehaviorComponent>())
	{
		const SWeaponAmmoParams ammoParams = pBehaviorComponent->GetAmmoParams();
		m_clipSize = max(0, ammoParams.clipSize);
		m_clipAmmo = m_clipSize;
		m_reserveAmmo = max(0, ammoParams.startingReserve);
		m_bAmmoInitialized = true;

		const SWeaponLauncherParams launcherParams = pBehaviorComponent->GetLauncherParams();
		m_bLauncherEnabled = launcherParams.enabled;
		m_launcherAmmo = m_bLauncherEnabled ? max(0, launcherParams.capacity) : 0;
		m_launcherReserve = m_bLauncherEnabled ? max(0, launcherParams.startingReserve) : 0;

		if (UsesAmmo())
			LogAmmo("initialized");
	}
}

void CWeaponComponent::PlayDryFireSound()
{
	CPlayerComponent* pOwner = GetOwnerPlayer();
	const auto* pBehaviorComponent = m_pEntity->GetComponent<CWeaponBehaviorComponent>();
	if (!pOwner || !pBehaviorComponent)
		return;

	// Dry Fire Sound property of the weapon's Fire group (empty = no sound)
	const SWeaponFireParams params = pBehaviorComponent->GetFireParams();
	if (params.dryFireSound.empty())
		return;
	const char* szSound = params.dryFireSound.c_str();

	// Played on the owner's audio object, like the other weapon sounds
	if (IEntityAudioComponent* pAudio = pOwner->GetEntity()->GetOrCreateComponent<IEntityAudioComponent>())
	{
		pAudio->ExecuteTrigger(CryAudio::StringToId(szSound));
	}
}

void CWeaponComponent::StartBurstSound(const SWeaponFireParams& params)
{
	CPlayerComponent* pOwner = GetOwnerPlayer();
	if (!pOwner || m_bBurstSoundPlaying)
		return;

	const bool bFirstPerson = pOwner->IsLocalClient() && !pOwner->m_bIsThirdPersonCamera;
	const string& startSound = bFirstPerson ? params.burstStartSound1P : params.burstStartSound3P;
	if (startSound.empty())
		return;

	// Played on the owner's audio object, like the other weapon sounds
	if (IEntityAudioComponent* pAudio = pOwner->GetEntity()->GetOrCreateComponent<IEntityAudioComponent>())
	{
		pAudio->ExecuteTrigger(CryAudio::StringToId(startSound.c_str()));
		m_burstStopSound = bFirstPerson ? params.burstStopSound1P : params.burstStopSound3P;
		m_bBurstSoundPlaying = true;

		if (auto* pBehaviorComponent = m_pEntity->GetComponent<CWeaponBehaviorComponent>())
		{
			pBehaviorComponent->OnBurstSound(true);
		}
	}
}

void CWeaponComponent::StopBurstSound()
{
	if (!m_bBurstSoundPlaying)
		return;

	m_bBurstSoundPlaying = false;

	if (auto* pBehaviorComponent = m_pEntity->GetComponent<CWeaponBehaviorComponent>())
	{
		pBehaviorComponent->OnBurstSound(false);
	}

	CPlayerComponent* pOwner = GetOwnerPlayer();
	if (!pOwner || m_burstStopSound.empty())
		return;

	if (IEntityAudioComponent* pAudio = pOwner->GetEntity()->GetOrCreateComponent<IEntityAudioComponent>())
	{
		pAudio->ExecuteTrigger(CryAudio::StringToId(m_burstStopSound.c_str()));
	}
}

void CWeaponComponent::UpdateBurstSound()
{
	if (!m_bBurstSoundPlaying)
		return;

	const auto* pBehaviorComponent = m_pEntity->GetComponent<CWeaponBehaviorComponent>();
	const float fireRate = pBehaviorComponent ? pBehaviorComponent->GetFireParams().fireRate : 0.0f;
	const float shotInterval = fireRate > 0.0f ? 60.0f / fireRate : 0.0f;

	// The last shot is heard whole, but the loop must stop before it reaches a shot that isn't fired
	const bool bMoreShots = m_bTriggerHeld && m_clipAmmo > 0 && !IsReloading();
	if (m_timeSinceLastShot >= shotInterval * (bMoreShots ? 2.0f : 0.8f))
	{
		StopBurstSound();
	}
}

bool CWeaponComponent::FireLauncher()
{
	InitializeAmmo();

	CPlayerComponent* pOwner = GetOwnerPlayer();
	const auto* pBehaviorComponent = m_pEntity->GetComponent<CWeaponBehaviorComponent>();
	if (!m_bLauncherEnabled || !pOwner || !pBehaviorComponent || m_pEntity->IsHidden() || IsReloading())
		return false;

	if (m_launcherAmmo <= 0)
		return ReloadLauncher();

	const SWeaponLauncherParams params = pBehaviorComponent->GetLauncherParams();

	--m_launcherAmmo;
	CryLogAlways("[Weapon] %s launcher fired: %d (reserve %d)", m_pDisplayName.c_str(), m_launcherAmmo, m_launcherReserve);

	// The rifle's burst stops: the hand moves to the launcher trigger
	m_bTriggerHeld = false;
	StopBurstSound();

	const bool bFirstPerson = pOwner->IsLocalClient() && !pOwner->m_bIsThirdPersonCamera;
	const string& sound = bFirstPerson ? params.fireSound1P : params.fireSound3P;
	if (!sound.empty())
	{
		if (IEntityAudioComponent* pAudio = pOwner->GetEntity()->GetOrCreateComponent<IEntityAudioComponent>())
		{
			pAudio->ExecuteTrigger(CryAudio::StringToId(sound.c_str()));
		}
	}

	if (gEnv->bServer)
	{
		SpawnGrenade(params);
	}

	// No fire animation: the whole weapon is thrown back and up (like the MP5 grenade in Half-Life)
	if (pOwner->IsLocalClient())
	{
		const float kickMultiplier = m_bAiming ? max(0.0f, pBehaviorComponent->GetAimParams().kickMultiplier) : 1.0f;
		pOwner->AddWeaponKick(params.kickBack, params.kickUp, 0.0f, params.kickRoll, params.kickFrequency, params.kickDamping, max(0.5f, kickMultiplier));
		const SWeaponFireParams fireParams = pBehaviorComponent->GetFireParams();
		pOwner->AddRecoil(params.recoilPitch, 0.0f, fireParams.recoilMaxPitch + params.recoilPitch, fireParams.recoilRecovery, 0.3f);
	}

	m_launcherAutoReloadDelay = params.autoReload ? 0.6f : -1.0f;
	return true;
}

void CWeaponComponent::SpawnGrenade(const SWeaponLauncherParams& params)
{
	CPlayerComponent* pOwner = GetOwnerPlayer();
	if (!pOwner)
		return;

	Vec3 eye, aimDirection;
	pOwner->GetAimRay(eye, aimDirection);

	// Muzzle of the launcher: on the firstperson model when it's shown, otherwise on the weapon entity (thirdperson model)
	Matrix34 weaponTM = m_pEntity->GetWorldTM();
	if (pOwner->IsLocalClient() && !pOwner->m_bIsThirdPersonCamera)
	{
		if (ICharacterInstance* pArms = pOwner->m_pAnimationComponent1P->GetCharacter())
		{
			if (IAttachment* pAttachment = pArms->GetIAttachmentManager()->GetInterfaceByName("weapon"))
			{
				weaponTM = Matrix34(pAttachment->GetAttWorldAbsolute());
			}
		}
	}
	Vec3 muzzle = weaponTM.TransformPoint(params.muzzle);

	IPhysicalEntity* pSkip[2];
	int numSkip = 0;
	if (IPhysicalEntity* pOwnerPhysics = pOwner->GetEntity()->GetPhysics())
		pSkip[numSkip++] = pOwnerPhysics;
	if (IPhysicalEntity* pWeaponPhysics = m_pEntity->GetPhysics())
		pSkip[numSkip++] = pWeaponPhysics;

	// Aim at what's under the crosshair (or far away), from the muzzle
	ray_hit hit;
	const float range = 300.0f;
	Vec3 target = eye + aimDirection * range;
	if (gEnv->pPhysicalWorld->RayWorldIntersection(eye, aimDirection * range, ent_all, rwi_stop_at_pierceable | rwi_colltype_any, &hit, 1, pSkip, numSkip) > 0)
		target = hit.pt;

	// A wall between the eye and the muzzle: start from the eye instead, so the grenade doesn't go through it
	ray_hit blocked;
	if (gEnv->pPhysicalWorld->RayWorldIntersection(eye, muzzle - eye, ent_all, rwi_stop_at_pierceable | rwi_colltype_any, &blocked, 1, pSkip, numSkip) > 0)
		muzzle = eye;

	Vec3 direction = target - muzzle;
	if (direction.GetLengthSquared() < 1.0f || direction.Dot(aimDirection) <= 0.0f)
		direction = aimDirection;
	direction.Normalize();

	SEntitySpawnParams spawnParams;
	spawnParams.pClass = gEnv->pEntitySystem->GetClassRegistry()->GetDefaultClass();
	spawnParams.sName = "Grenade";
	spawnParams.vPosition = muzzle;
	spawnParams.qRotation = Quat::CreateRotationVDir(direction);
	spawnParams.nFlags = ENTITY_FLAG_CLIENT_ONLY;

	if (IEntity* pGrenadeEntity = gEnv->pEntitySystem->SpawnEntity(spawnParams))
	{
		pGrenadeEntity->GetOrCreateComponent<CGrenadeComponent>()->Launch(params, direction, pOwner->GetEntityId());
	}
}

bool CWeaponComponent::ReloadLauncher()
{
	const auto* pBehaviorComponent = m_pEntity->GetComponent<CWeaponBehaviorComponent>();
	CPlayerComponent* pPlayer = GetOwnerPlayer();
	if (!m_bLauncherEnabled || !pBehaviorComponent || !pPlayer || IsReloading() || m_launcherReserve <= 0)
		return false;

	const SWeaponLauncherParams params = pBehaviorComponent->GetLauncherParams();
	if (m_launcherAmmo >= max(1, params.capacity))
		return false;

	m_bTriggerHeld = false;
	StopBurstSound();
	SetAiming(false);

	m_bLauncherReloading = true;
	m_launcherReloadTime = 0.0f;
	m_launcherAutoReloadDelay = -1.0f;
	if (!params.reloadFragment.empty())
	{
		pPlayer->QueueFragmentOnScope(params.reloadFragment.c_str(), EPlayerScopes::Scope_2, true);
	}
	CryLogAlways("[Weapon] %s launcher reload started", m_pDisplayName.c_str());
	return true;
}

void CWeaponComponent::UpdateLauncher(float frameTime)
{
	if (!m_bLauncherEnabled)
		return;

	CPlayerComponent* pPlayer = GetOwnerPlayer();
	const bool bInHand = pPlayer && !m_pEntity->IsHidden();

	if (m_launcherAutoReloadDelay >= 0.0f && bInHand)
	{
		m_launcherAutoReloadDelay -= frameTime;
		if (m_launcherAutoReloadDelay < 0.0f)
		{
			m_launcherAutoReloadDelay = -1.0f;
			if (m_launcherAmmo <= 0 && !ReloadLauncher())
			{
				// Busy (e.g. reloading the rifle): try again a bit later
				m_launcherAutoReloadDelay = m_launcherReserve > 0 ? 0.3f : -1.0f;
			}
		}
	}

	if (!m_bLauncherReloading)
		return;

	if (!bInHand)
	{
		StopLauncherReload(false);
		return;
	}

	// Done when the firstperson reload fragment has ended (or after the timeout if it never plays)
	m_launcherReloadTime += frameTime;
	const auto* pBehaviorComponent = m_pEntity->GetComponent<CWeaponBehaviorComponent>();
	const float timeout = pBehaviorComponent ? max(0.2f, pBehaviorComponent->GetLauncherParams().reloadTimeout) : 3.0f;
	const IActionPtr& pAction = pPlayer->GetTorso1PAction();
	const bool bPlaying = pAction && (pAction->GetStatus() == IAction::Pending || pAction->GetStatus() == IAction::Installed);
	if ((m_launcherReloadTime < 0.3f || bPlaying) && m_launcherReloadTime < timeout)
		return;

	StopLauncherReload(true);
}

void CWeaponComponent::StopLauncherReload(bool bFinished)
{
	if (!m_bLauncherReloading)
		return;

	m_bLauncherReloading = false;
	m_bBurstShotFired = false;

	if (bFinished && m_launcherReserve > 0)
	{
		const auto* pBehaviorComponent = m_pEntity->GetComponent<CWeaponBehaviorComponent>();
		const int capacity = pBehaviorComponent ? max(1, pBehaviorComponent->GetLauncherParams().capacity) : 1;
		const int taken = min(capacity - m_launcherAmmo, m_launcherReserve);
		m_launcherAmmo += taken;
		m_launcherReserve -= taken;
	}

	CryLogAlways("[Weapon] %s launcher reload %s: %d (reserve %d)", m_pDisplayName.c_str(), bFinished ? "finished" : "cancelled", m_launcherAmmo, m_launcherReserve);
}

bool CWeaponComponent::AddReserveAmmo(int amount)
{
	InitializeAmmo();

	if (!UsesAmmo() || amount <= 0)
		return false;

	m_reserveAmmo += amount;
	LogAmmo("ammo picked up");

	return true;
}

void CWeaponComponent::FinishReload()
{
	m_bReloadPending = false;
	// With the trigger still held, the time spent reloading must not be caught up with extra shots: a new burst starts
	m_bBurstShotFired = false;

	const int needed = m_clipSize - m_clipAmmo;
	const int taken = min(needed, m_reserveAmmo);

	m_clipAmmo += taken;
	m_reserveAmmo -= taken;

	LogAmmo("reloaded");
}

bool CWeaponComponent::IsActionActive(EWeaponActionType type) const
{
	if (!m_pWeaponAction || m_weaponActionType != type)
		return false;

	const IAction::EStatus status = m_pWeaponAction->GetStatus();
	return status == IAction::Pending || status == IAction::Installed;
}

bool CWeaponComponent::IsLastShotPlaying() const
{
	const auto* pBehaviorComponent = m_pEntity->GetComponent<CWeaponBehaviorComponent>();
	if (pBehaviorComponent && pBehaviorComponent->GetFireParams().fireRate > 0.0f)
		return m_timeSinceLastShot < 0.3f;

	return IsActionActive(EWeaponActionType::Fire);
}

bool CWeaponComponent::IsActionPlaying(EWeaponActionType type) const
{
	// Only an installed (actually playing) action counts: a pending action that never
	// gets installed (e.g. missing character) must not lock the weapon forever.
	return m_pWeaponAction && m_weaponActionType == type && m_pWeaponAction->GetStatus() == IAction::Installed;
}

void CWeaponComponent::LogAmmo(const char* szReason) const
{
	CryLogAlways("[Weapon] %s %s: %d/%d (reserve %d)", m_pDisplayName.c_str(), szReason, m_clipAmmo, m_clipSize, m_reserveAmmo);
}

bool CWeaponComponent::ReloadsOneRoundAtATime() const
{
	const auto* pBehaviorComponent = m_pEntity ? m_pEntity->GetComponent<CWeaponBehaviorComponent>() : nullptr;
	return pBehaviorComponent && pBehaviorComponent->GetAmmoParams().reloadOneRoundAtATime && UsesAmmo();
}

CPlayerComponent* CWeaponComponent::GetOwnerPlayer() const
{
	if (!m_pItemComponent)
		return nullptr;

	IEntity* pOwner = gEnv->pEntitySystem->GetEntity((EntityId)m_pItemComponent->GetOwner());
	return pOwner ? pOwner->GetComponent<CPlayerComponent>() : nullptr;
}

void CWeaponComponent::QueuePlayerReloadFragment(const char* szFragment)
{
	if (CPlayerComponent* pPlayer = GetOwnerPlayer())
	{
		// Same scopes the Schematyc reload graph uses: firstperson arms and thirdperson torso
		pPlayer->QueueFragmentOnScope(szFragment, EPlayerScopes::Scope_2, true);
		pPlayer->QueueFragmentOnScope(szFragment, EPlayerScopes::Scope_8, true);
	}

	m_roundReloadStepTime = 0.0f;
}

void CWeaponComponent::UpdateRoundReload(float frameTime)
{
	m_roundReloadStepTime += frameTime;

	CPlayerComponent* pPlayer = GetOwnerPlayer();
	if (!pPlayer)
	{
		StopRoundReload(false);
		return;
	}

	// Wait for the current step's firstperson fragment to end.
	// Safety net: if it never starts or never ends (missing fragment), move on after the weapon's Reload Step Timeout.
	const IActionPtr& pAction = pPlayer->GetTorso1PAction();
	const bool bStepPlaying = pAction && (pAction->GetStatus() == IAction::Pending || pAction->GetStatus() == IAction::Installed);
	const auto* pTimeoutBehavior = m_pEntity->GetComponent<CWeaponBehaviorComponent>();
	const float maxStepTime = pTimeoutBehavior ? max(0.1f, pTimeoutBehavior->GetAmmoParams().reloadStepTimeout) : 3.0f;

	if (bStepPlaying && m_roundReloadStepTime < maxStepTime)
		return;

	if (m_roundReloadState == ERoundReloadState::InsertRound)
	{
		// The round goes in once its insert animation has finished
		if (m_clipAmmo < m_clipSize && m_reserveAmmo > 0)
		{
			++m_clipAmmo;
			--m_reserveAmmo;
			LogAmmo("round loaded");
		}
	}

	StartNextRoundOrExit();
}

void CWeaponComponent::StartNextRoundOrExit()
{
	if (m_clipAmmo < m_clipSize && m_reserveAmmo > 0)
	{
		m_roundReloadState = ERoundReloadState::InsertRound;
		QueuePlayerReloadFragment("reload_shell");
	}
	else
	{
		StopRoundReload(true);
	}
}

void CWeaponComponent::StopRoundReload(bool playExitAnimation)
{
	if (m_roundReloadState == ERoundReloadState::None)
		return;

	m_bBurstShotFired = false;
	m_roundReloadState = ERoundReloadState::None;

	if (playExitAnimation)
	{
		// Cosmetic: the weapon is usable again right away, firing can cut this animation
		QueuePlayerReloadFragment("exit_reload");
	}

	LogAmmo("reload finished");
}

bool CWeaponComponent::Reload()
{
	if (!m_pEntity)
		return false;

	InitializeAmmo();

	if (UsesAmmo())
	{
		// No reload animation when it can't do anything
		if (IsReloading() || m_clipAmmo >= m_clipSize || m_reserveAmmo <= 0)
			return false;
	}

	// Lower the sights first: the zoom_out fragment would replace the reload one and end the reload at once.
	// The Update event raises them again after the reload if alt fire is still held
	SetAiming(false);

	if (ReloadsOneRoundAtATime())
	{
		// Driven from C++ instead of the Schematyc reload graph (which plays the single "reload" fragment)
		if (auto* pBehaviorComponent = m_pEntity->GetComponent<CWeaponBehaviorComponent>())
		{
			pBehaviorComponent->Reload();
		}

		m_roundReloadState = ERoundReloadState::Begin;
		QueuePlayerReloadFragment("begin_reload");
		LogAmmo("reload started");

		return true;
	}

	if (auto* pBehaviorComponent = m_pEntity->GetComponent<CWeaponBehaviorComponent>())
	{
		pBehaviorComponent->Reload();
	}
	if (Schematyc::IObject* const pSchematycObject = m_pEntity->GetSchematycObject())
	{
		pSchematycObject->ProcessSignal(SReload(), GetGUID());
	}

	// The clip is refilled in the Update event once the reload animation has finished
	if (UsesAmmo())
		m_bReloadPending = true;

	return true;
}

bool CWeaponComponent::StartFire()
{
	// Automatic weapons keep firing from the Update event while the trigger is held
	m_bTriggerHeld = true;
	m_bBurstShotFired = false;

	return TryFire(true);
}

bool CWeaponComponent::TryFire(bool bTriggerPressed)
{
	if (!m_pEntity)
		return false;

	InitializeAmmo();

	const auto* pFireBehavior = m_pEntity->GetComponent<CWeaponBehaviorComponent>();
	const SWeaponFireParams fireParams = pFireBehavior ? pFireBehavior->GetFireParams() : SWeaponFireParams();

	if (fireParams.fireRate > 0.0f)
	{
		// Fixed fire rate: the next shot can interrupt the fire animation
		if (m_timeSinceLastShot < 60.0f / fireParams.fireRate)
			return false;
	}
	else if (IsActionPlaying(EWeaponActionType::Fire))
	{
		// Wait for the previous fire animation to finish before firing again
		return false;
	}

	if (UsesAmmo())
	{
		// A one round at a time reload is interrupted by firing, as long as there's a round to fire
		if (m_roundReloadState != ERoundReloadState::None && m_clipAmmo > 0)
		{
			StopRoundReload(false);
		}

		// Can't fire while reloading or with an empty clip
		if (IsReloading())
			return false;

		if (m_clipAmmo <= 0)
		{
			// Click of the empty weapon, once per trigger pull (not every frame of an automatic burst)
			if (bTriggerPressed)
			{
				PlayDryFireSound();
			}
			return false;
		}

		--m_clipAmmo;
		LogAmmo("fired");
	}

	// Consecutive shots of a burst: one continuous sound. The first shot plays its own, so a single tap sounds right
	if (fireParams.automatic && fireParams.fireRate > 0.0f && m_bBurstShotFired && !bTriggerPressed)
	{
		StartBurstSound(fireParams);
	}
	const bool bBurstContinues = m_bBurstShotFired && !bTriggerPressed;
	m_bBurstShotFired = true;

	if (auto* pBehaviorComponent = m_pEntity->GetComponent<CWeaponBehaviorComponent>())
	{
		pBehaviorComponent->StartFire();
	}

	if (Schematyc::IObject* const pSchematycObject = m_pEntity->GetSchematycObject())
	{
		pSchematycObject->ProcessSignal(SStartFire(), GetGUID());
	}

	FireShot();

	// The time past the exact moment of this shot counts for the next one, otherwise the frame rate slows the burst down
	const float shotInterval = fireParams.fireRate > 0.0f ? 60.0f / fireParams.fireRate : 0.0f;
	m_timeSinceLastShot = bBurstContinues && shotInterval > 0.0f ? m_timeSinceLastShot - shotInterval : 0.0f;

	// View kick for the player holding the weapon (the shots follow the view, so recoil affects aim)
	if (CPlayerComponent* pRecoilOwner = GetOwnerPlayer())
	{
		if (pRecoilOwner->IsLocalClient())
		{
			const SWeaponAimParams aimParams = pFireBehavior ? pFireBehavior->GetAimParams() : SWeaponAimParams();
			const float recoilMultiplier = m_bAiming ? max(0.0f, aimParams.recoilMultiplier) : 1.0f;
			pRecoilOwner->AddWeaponKick(fireParams, m_bAiming ? max(0.0f, aimParams.kickMultiplier) : 1.0f);
			pRecoilOwner->AddRecoil(fireParams.recoilPitch * recoilMultiplier, fireParams.recoilYaw * recoilMultiplier, fireParams.recoilMaxPitch, fireParams.recoilRecovery, fireParams.recoilRecoveryDelay);
		}
	}

	return true;
}

namespace
{
	// Uniformly random direction inside a cone around 'direction' with the given half angle (radians)
	Vec3 RandomDirectionInCone(const Vec3& direction, float halfAngle)
	{
		if (halfAngle <= 0.0f)
			return direction;

		// Uniform distribution over the spherical cap, in a space where y is the cone axis
		const float cosZ = cry_random(cosf(halfAngle), 1.0f);
		const float sinZ = sqrt_tpl(max(0.0f, 1.0f - cosZ * cosZ));
		const float phi = cry_random(0.0f, gf_PI2);

		const Vec3 local(sinZ * cos_tpl(phi), cosZ, sinZ * sin_tpl(phi));

		// Rotation whose y axis (column 1) is the cone direction
		return Matrix33::CreateRotationVDir(direction) * local;
	}

	// Type and name of the surface hit (e.g. "metal mat_metal"), used to pick bullet holes and impact effects
	stack_string GetSurfaceDescription(int surfaceIndex)
	{
		stack_string description;

		if (ISurfaceTypeManager* pSurfaceTypes = gEnv->p3DEngine->GetMaterialManager()->GetSurfaceTypeManager())
		{
			if (ISurfaceType* pSurfaceType = pSurfaceTypes->GetSurfaceType(surfaceIndex, "WeaponImpact"))
			{
				description.Format("%s %s", pSurfaceType->GetType(), pSurfaceType->GetName());
			}
		}

		return description;
	}

	// Impact particle effect for the surface hit (Assets/Libs/Particles/bullet.xml, "bullet.hit_<surface>.a")
	const char* GetImpactEffectName(const char* szSurface, bool bFlesh)
	{
		if (bFlesh)
			return "bullet.hit_flesh.a";

		// Ordered: more specific names first
		static const struct { const char* szKeyword; const char* szEffect; } s_effects[] =
		{
			{ "metal",    "bullet.hit_metal.a" },
			{ "wood",     "bullet.hit_wood.a" },
			{ "glass",    "bullet.hit_glass.a" },
			{ "water",    "bullet.hit_water.a" },
			{ "snow",     "bullet.hit_snow.a" },
			{ "ice",      "bullet.hit_ice.a" },
			{ "rock",     "bullet.hit_rock.a" },
			{ "stone",    "bullet.hit_rock.a" },
			{ "concrete", "bullet.hit_concrete.a" },
			{ "grass",    "bullet.hit_grass.a" },
			{ "leaf",     "bullet.hit_leaf.a" },
			{ "leaves",   "bullet.hit_leaf.a" },
			{ "soil",     "bullet.hit_soil.a" },
			{ "dirt",     "bullet.hit_soil.a" },
			{ "mud",      "bullet.hit_soil.a" },
			{ "sand",     "bullet.hit_soil.a" },
			{ "fabric",   "bullet.hit_fabric.a" },
			{ "cloth",    "bullet.hit_fabric.a" },
			{ "rubber",   "bullet.hit_rubber.a" },
			{ "plastic",  "bullet.hit_rubber.a" },
			{ "flesh",    "bullet.hit_flesh.a" },
		};

		for (const auto& entry : s_effects)
		{
			if (CryStringUtils::stristr(szSurface, entry.szKeyword))
				return entry.szEffect;
		}

		return "bullet.hit_default.a";
	}

	void SpawnImpactEffect(const ray_hit& hit, bool bFlesh, float scale)
	{
		if (!gEnv->pParticleManager)
			return;

		const char* szEffect = GetImpactEffectName(GetSurfaceDescription(hit.surface_idx).c_str(), bFlesh);

		IParticleEffect* pEffect = gEnv->pParticleManager->FindEffect(szEffect, "WeaponImpact");
		if (!pEffect)
			pEffect = gEnv->pParticleManager->FindEffect("bullet.hit_default.a", "WeaponImpact");

		if (pEffect)
		{
			// Oriented along the surface normal, so sparks and dust fly out of the surface
			pEffect->Spawn(ParticleLoc(hit.pt, hit.n, scale));
		}

		if (g_pGameCVars && g_pGameCVars->g_weaponDebugHits)
		{
			CryLogAlways("[Weapon] Impact effect '%s' (surface '%s')%s", szEffect, GetSurfaceDescription(hit.surface_idx).c_str(), pEffect ? "" : " NOT FOUND");
		}
	}

	// Bullet hole material for the surface type hit (Assets/Materials/decals/...)
	const char* GetBulletHoleMaterial(int surfaceIndex)
	{
		const stack_string surface = GetSurfaceDescription(surfaceIndex);
		const char* szSurfaceType = surface.c_str();

		if (CryStringUtils::stristr(szSurfaceType, "metal"))
			return "Materials/decals/metal/bulletdecal";
		if (CryStringUtils::stristr(szSurfaceType, "wood"))
			return "Materials/decals/wood/bullet_wood";
		if (CryStringUtils::stristr(szSurfaceType, "rock"))
			return "Materials/decals/rock/bullet_rockforest";

		// Default (concrete and everything else): one of the two concrete holes at random
		return cry_random(0, 1) == 0 ? "Materials/decals/concrete/concrete_hole_1" : "Materials/decals/concrete/concrete_hole_2";
	}

	// Render node of the object hit, so the decal can be wrapped onto its geometry
	IRenderNode* GetHitRenderNode(const ray_hit& hit)
	{
		if (!hit.pCollider)
			return nullptr;

		// Static geometry (brushes, designer objects, vegetation)
		if (hit.pCollider->GetiForeignData() == PHYS_FOREIGN_ID_STATIC)
			return static_cast<IRenderNode*>(hit.pCollider->GetForeignData(PHYS_FOREIGN_ID_STATIC));

		// Entities
		if (IEntity* pEntity = gEnv->pEntitySystem->GetEntityFromPhysics(hit.pCollider))
			return pEntity->GetRenderNode();

		return nullptr;
	}

	void SpawnBulletHole(const ray_hit& hit, const Vec3& direction, float size, float lifetime)
	{
		CryEngineDecalInfo decal;
		decal.vPos = hit.pt;
		decal.vNormal = hit.n;
		decal.vHitDirection = direction;
		decal.fSize = size;
		decal.fLifeTime = max(0.1f, lifetime);
		// Random rotation so the holes don't all look the same
		decal.fAngle = cry_random(0.0f, gf_PI2);
		decal.bSkipOverlappingTest = true;
		cry_strcpy(decal.szMaterialName, GetBulletHoleMaterial(hit.surface_idx));

		// Wrap the decal onto the object hit; without one (e.g. terrain) fall back to a projected (deferred) decal
		decal.ownerInfo.pRenderNode = GetHitRenderNode(hit);
		decal.bDeferred = decal.ownerInfo.pRenderNode == nullptr;

		if (g_pGameCVars && g_pGameCVars->g_weaponDebugHits)
		{
			CryLogAlways("[Weapon] Bullet hole '%s' size %.2f, owner render node %s", decal.szMaterialName, size,
				decal.ownerInfo.pRenderNode ? "found" : "none (deferred)");
		}

		gEnv->p3DEngine->CreateDecal(decal);
	}
}

void CWeaponComponent::FireShot()
{
	// Every machine traces the shot for the cosmetic effects (bullet holes),
	// but hits, damage and impulses are decided by the server only (the authority in multiplayer, the host in single player)
	if (!gEnv->pPhysicalWorld)
		return;

	const bool bIsServer = gEnv->bServer;

	CPlayerComponent* pOwner = GetOwnerPlayer();
	if (!pOwner)
		return;

	const auto* pBehaviorComponent = m_pEntity->GetComponent<CWeaponBehaviorComponent>();
	const SWeaponFireParams params = pBehaviorComponent ? pBehaviorComponent->GetFireParams() : SWeaponFireParams();

	const int pellets = max(1, params.pellets);
	const float range = max(0.1f, params.range);
	const float spreadMultiplier = pBehaviorComponent && m_bAiming ? max(0.0f, pBehaviorComponent->GetAimParams().spreadMultiplier) : 1.0f;
	const float spreadHalfAngle = DEG2RAD(clamp_tpl(params.spreadAngle * spreadMultiplier, 0.0f, 89.0f));

	Vec3 origin, aimDirection;
	pOwner->GetAimRay(origin, aimDirection);

	// Don't hit the shooter or the weapon itself
	IPhysicalEntity* skipEntities[2];
	int numSkipEntities = 0;
	if (IPhysicalEntity* pOwnerPhysics = pOwner->GetEntity()->GetPhysics())
		skipEntities[numSkipEntities++] = pOwnerPhysics;
	if (IPhysicalEntity* pWeaponPhysics = m_pEntity->GetPhysics())
		skipEntities[numSkipEntities++] = pWeaponPhysics;

	IPersistantDebug* pDebug = nullptr;
	if (g_pGameCVars && g_pGameCVars->g_weaponDebugHits && gEnv->pGameFramework)
	{
		pDebug = gEnv->pGameFramework->GetIPersistantDebug();
		pDebug->Begin("WeaponHits", false);
	}
	const float debugTime = 3.0f;

	// Damage is summed per target, so a shotgun blast applies one TakeDamage (one "On TakeDamage" signal) per entity hit
	std::vector<std::pair<EntityId, int>> damagedEntities;

	for (int pellet = 0; pellet < pellets; ++pellet)
	{
		const Vec3 direction = RandomDirectionInCone(aimDirection, spreadHalfAngle);

		ray_hit hit;
		const int numHits = gEnv->pPhysicalWorld->RayWorldIntersection(origin, direction * range, ent_all,
			rwi_stop_at_pierceable | rwi_colltype_any, &hit, 1, skipEntities, numSkipEntities);

		if (numHits <= 0 || !hit.pCollider)
		{
			if (pDebug)
				pDebug->AddLine(origin, origin + direction * range, ColorF(1.0f, 1.0f, 1.0f, 0.3f), debugTime);
			continue;
		}

		// Push physicalized objects that can move
		if (bIsServer && params.impactImpulse > 0.0f && hit.pCollider->GetType() != PE_STATIC)
		{
			pe_action_impulse impulse;
			impulse.impulse = direction * params.impactImpulse;
			impulse.point = hit.pt;
			impulse.partid = hit.partid;
			hit.pCollider->Action(&impulse);
		}

		bool bDamaged = false;
		IEntity* pHitEntity = gEnv->pEntitySystem->GetEntityFromPhysics(hit.pCollider);
		if (pHitEntity && pHitEntity->GetComponent<CHealthComponent>())
		{
			bDamaged = true;

			if (bIsServer)
			{
				auto it = std::find_if(damagedEntities.begin(), damagedEntities.end(),
					[pHitEntity](const std::pair<EntityId, int>& entry) { return entry.first == pHitEntity->GetId(); });

				if (it != damagedEntities.end())
					it->second += params.damage;
				else
					damagedEntities.emplace_back(pHitEntity->GetId(), params.damage);
			}
		}

		// Bullet holes on surfaces, not on characters (those will get blood/wound effects)
		if (!bDamaged && params.bulletHoleSize > 0.0f)
		{
			SpawnBulletHole(hit, direction, params.bulletHoleSize, params.bulletHoleLifetime);
		}

		// Impact particles: per surface type, flesh on targets with health
		if (params.impactEffectScale > 0.0f)
		{
			SpawnImpactEffect(hit, bDamaged, params.impactEffectScale);
		}

		if (pDebug)
		{
			const ColorF color = bDamaged ? ColorF(1.0f, 0.0f, 0.0f, 1.0f) : ColorF(1.0f, 1.0f, 0.0f, 1.0f);
			pDebug->AddLine(origin, hit.pt, ColorF(1.0f, 1.0f, 1.0f, 0.3f), debugTime);
			pDebug->AddSphere(hit.pt, 0.03f, color, debugTime);
		}
	}

	for (const std::pair<EntityId, int>& entry : damagedEntities)
	{
		if (IEntity* pHitEntity = gEnv->pEntitySystem->GetEntity(entry.first))
		{
			if (CHealthComponent* pHealth = pHitEntity->GetComponent<CHealthComponent>())
			{
				pHealth->TakeDamage(entry.second);
				CryLogAlways("[Weapon] %s hit %s for %d damage", m_pDisplayName.c_str(), pHitEntity->GetName(), entry.second);
			}
		}
	}
}
void CWeaponComponent::StopFire()
{
	m_bTriggerHeld = false;

	if (!m_pEntity)
		return;

	if (auto* pBehaviorComponent = m_pEntity->GetComponent<CWeaponBehaviorComponent>())
	{
		pBehaviorComponent->StopFire();
	}
	if (Schematyc::IObject* const pSchematycObject = m_pEntity->GetSchematycObject())
	{
		pSchematycObject->ProcessSignal(SStopFire(), GetGUID());
	}
}

void CWeaponComponent::StartAltFire()
{
	m_bAltFireHeld = true;

	if (!IsReloading())
	{
		SetAiming(true);
	}
}

void CWeaponComponent::StopAltFire()
{
	m_bAltFireHeld = false;
	SetAiming(false);
}

void CWeaponComponent::SetAiming(bool bAiming)
{
	if (!m_pEntity || m_bAiming == bAiming)
		return;

	m_bAiming = bAiming;

	if (bAiming)
	{
		if (auto* pBehaviorComponent = m_pEntity->GetComponent<CWeaponBehaviorComponent>())
		{
			pBehaviorComponent->StartAltFire();
		}
		if (Schematyc::IObject* const pSchematycObject = m_pEntity->GetSchematycObject())
		{
			pSchematycObject->ProcessSignal(SStartAltFire(), GetGUID());
		}
		return;
	}

	if (auto* pBehaviorComponent = m_pEntity->GetComponent<CWeaponBehaviorComponent>())
	{
		pBehaviorComponent->StopAltFire();
	}
	if (Schematyc::IObject* const pSchematycObject = m_pEntity->GetSchematycObject())
	{
		pSchematycObject->ProcessSignal(SStopAltFire(), GetGUID());
	}
}

void CWeaponComponent::SetMesh(Schematyc::GeomFileName FilePath)
{
	if (m_pMeshComponent)
	{
		if (FilePath.value != "")
		{
			m_pMeshComponent->SetFilePath(FilePath.value);
			m_pMeshComponent->LoadFromDisk();
			m_pMeshComponent->ResetObject();
		}
	}
}
void CWeaponComponent::SetAnimationMesh(Schematyc::CharacterFileName FilePath)
{
	if (m_pAnimationComponent)
	{
		if (FilePath.value != "")
		{
			m_pAnimationComponent->SetCharacterFile(FilePath.value);
			m_pAnimationComponent->LoadFromDisk();
			m_pAnimationComponent->ResetCharacter();
		}
	}
}

// Might add this later
/*void CWeaponComponent::SetMeshTransform(CryTransform::CTransform transform)
{
	if (Cry::DefaultComponents::CStaticMeshComponent* meshComponent = m_pEntity->GetComponent<Cry::DefaultComponents::CStaticMeshComponent>())
	{
		meshComponent->SetTransformMatrix(transform.ToMatrix34());
	}
}*/

void CWeaponComponent::SetDisplayName(Schematyc::CSharedString name)
{
	m_pDisplayName = name;
}

void CWeaponComponent::SetWeaponType(Schematyc::CSharedString name)
{
	m_pWeaponType = name;
}

void CWeaponComponent::SetAnimationCodeName(Schematyc::CSharedString name)
{
	m_pAnimCodeName = name;
}

void CWeaponComponent::SetAnimationDatabase(Schematyc::MannequinAnimationDatabasePath FilePath)
{
	m_pAnimationComponent->SetMannequinAnimationDatabaseFile(FilePath.value);
	m_pAnimationComponent->LoadFromDisk();
	m_pAnimationComponent->ResetCharacter();
}

void CWeaponComponent::SetShadowsOnly(bool shadowsOnly)
{
	if (IStatObj* statObj = m_pEntity->GetStatObj(m_pMeshComponent->GetEntitySlotId()))
	{
		SetMaterialOpacity(statObj, 1, shadowsOnly ? 0.0f : 1.0f);
	}
}

void CWeaponComponent::SetMaterialOpacity(IStatObj* obj, int materialIndex, float opacity)
{
	IMaterial* original = obj->GetMaterial();

	IMaterial* clone = gEnv->p3DEngine->GetMaterialManager()->CloneMaterial(original);

	gEnv->p3DEngine->GetMaterialManager()->CopyMaterial(original, clone, MTL_COPY_DEFAULT);

	for (int i = 0; i < clone->GetSubMtlCount(); ++i)
	{
		clone->GetSubMtl(i)->SetGetMaterialParamFloat("opacity", opacity, false);
	}

	m_pEntity->SetSlotMaterial(m_pMeshComponent->GetEntitySlotId(), clone);
}
