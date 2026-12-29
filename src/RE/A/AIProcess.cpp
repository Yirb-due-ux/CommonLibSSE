#include "RE/A/AIProcess.h"

#include "RE/B/BipedAnim.h"
#include "RE/F/FixedStrings.h"
#include "RE/F/FormTraits.h"
#include "RE/H/HighProcessData.h"
#include "RE/I/InventoryEntryData.h"
#include "RE/M/MiddleHighProcessData.h"
#include "RE/N/NiAVObject.h"
#include "RE/N/NiNode.h"
#include "RE/P/PlayerCharacter.h"
#include "RE/P/ProcessType.h"
#include "SKSE/API.h"

namespace RE
{
#ifndef SKYRIM_SUPPORT_AE
	const NiPoint3* AIProcess::GetAnimationDelta() const
	{
		using func_t = decltype(&AIProcess::GetAnimationDelta);
		static REL::Relocation<func_t> func{ GetAnimationDeltaID };
		return func(this);
	}
#endif

	void AIProcess::AddToProcedureIndexRunning(Actor* a_actor, std::uint32_t a_num)
	{
		using func_t = decltype(&AIProcess::AddToProcedureIndexRunning);
		static REL::Relocation<func_t> func{ RELOCATION_ID(38198, 39158) };
		return func(this, a_actor, a_num);
	}

	void AIProcess::ClearActionHeadtrackTarget(bool a_defaultHold)
	{
		if (high) {
			high->ClearHeadtrackTarget(HighProcessData::HEAD_TRACK_TYPE::kAction, a_defaultHold);
		}
	}

	void AIProcess::ClearFurniture()
	{
#ifdef SKYRIM_SUPPORT_AE
		using func_t = decltype(&AIProcess::ClearFurniture);
		static REL::Relocation<func_t> func{ RELOCATION_ID(38773, 39798) };
		return func(this);
#else
		ClearFurnitureForActor(nullptr);
#endif
	}

#ifndef SKYRIM_SUPPORT_AE
	void AIProcess::ClearFurnitureForActor(Actor* a_actor)
	{
		// SE 0x679C8A compares the two pointers before writing through the player.
		if (!a_actor && !PlayerCharacter::GetSingleton()) {
			return;
		}

		using func_t = decltype(&AIProcess::ClearFurnitureForActor);
		static REL::Relocation<func_t> func{ REL::ID(38773) };  // AIProcess::ClearFurniture, SE 0x679C10
		func(this, a_actor);
	}

	bool AIProcess::HasHeadtrackTargetRequest() const noexcept
	{
		return middleHigh && middleHigh->hasHeadtrackTargetRequest;
	}

	bool AIProcess::CanSelectDefaultHeadtrackTarget() const
	{
		using func_t = decltype(&AIProcess::CanSelectDefaultHeadtrackTarget);
		static REL::Relocation<func_t> func{ REL::ID(38481) };  // AIProcess::CanSelectDefaultHeadtrackTarget, SE 0x659820
		return func(this);
	}

	void AIProcess::SetFurniture(Actor* a_actor, const ObjectRefHandle& a_furniture)
	{
		// An invalid handle or a sit/sleep transition can tail-call ClearFurniture(nullptr).
		if (!a_actor || !PlayerCharacter::GetSingleton()) {
			return;
		}

		using func_t = decltype(&AIProcess::SetFurniture);
		static REL::Relocation<func_t> func{ REL::ID(38909) };  // AIProcess::SetFurniture, SE 0x680C80
		func(this, a_actor, a_furniture);
	}

	void AIProcess::SetTarget(Actor* a_actor, const ObjectRefHandle& a_target)
	{
		if (!a_actor) {
			return;
		}

		using func_t = decltype(&AIProcess::SetTarget);
		static REL::Relocation<func_t> func{ REL::ID(38179) };  // AIProcess::SetTarget, SE 0x644200
		func(this, a_actor, a_target);
	}
#endif

	void AIProcess::ClearMuzzleFlashes()
	{
		using func_t = decltype(&AIProcess::ClearMuzzleFlashes);
		static REL::Relocation<func_t> func{ RELOCATION_ID(38495, 39504) };
		return func(this);
	}

	void AIProcess::ComputeLastTimeProcessed()
	{
		using func_t = decltype(&AIProcess::ComputeLastTimeProcessed);
		static REL::Relocation<func_t> func{ RELOCATION_ID(38158, 39116) };
		return func(this);
	}

#ifndef SKYRIM_SUPPORT_AE
	const NiAVObject* AIProcess::GetCachedFireNode() const noexcept
	{
		return middleHigh ? middleHigh->weaponBone : nullptr;
	}

	const NiAVObject* AIProcess::GetCachedWeaponNode() const noexcept
	{
		return middleHigh ? middleHigh->unk148 : nullptr;
	}
#endif

	float AIProcess::GetCachedHeight() const
	{
		return high ? high->cachedActorHeight : static_cast<float>(-1.0);
	}

	bhkCharacterController* AIProcess::GetCharController()
	{
		return middleHigh ? middleHigh->charController.get() : nullptr;
	}

	ActorHandle AIProcess::GetCommandingActor() const
	{
		return middleHigh ? middleHigh->commandingActor : ActorHandle{};
	}

	TESShout* AIProcess::GetCurrentShout()
	{
		return high ? high->currentShout : nullptr;
	}

	InventoryEntryData* AIProcess::GetCurrentWeapon(bool a_leftHand)
	{
		using func_t = decltype(&AIProcess::GetCurrentWeapon);
		static REL::Relocation<func_t> func{ RELOCATION_ID(38781, 39806) };
		return func(this, a_leftHand);
	}

	TESForm* AIProcess::GetEquippedLeftHand()
	{
		return equippedObjects[Hands::kLeft];
	}

	TESForm* AIProcess::GetEquippedRightHand()
	{
		return equippedObjects[Hands::kRight];
	}

	ObjectRefHandle AIProcess::GetHeadtrackTarget() const
	{
		using func_t = decltype(&AIProcess::GetHeadtrackTarget);
		static REL::Relocation<func_t> func{ RELOCATION_ID(38483, 39484) };
		return func(this);
	}

	bool AIProcess::GetIsSummonedCreature() const noexcept
	{
		return middleHigh && middleHigh->summonedCreature;
	}

	NiAVObject* AIProcess::GetMagicNode(const BSTSmartPointer<BipedAnim>& a_biped) const
	{
#ifdef SKYRIM_SUPPORT_AE
		if (middleHigh && a_biped && a_biped->root) {
			return a_biped->root->GetObjectByName(FixedStrings::GetSingleton()->npcRMagicNode);
		}
		return nullptr;
#else
		using func_t = decltype(&AIProcess::GetMagicNode);
		static REL::Relocation<func_t> func{ REL::ID(38804) };  // AIProcess::GetMagicNode, SE 0x67B3B0
		return func(this, a_biped);
#endif
	}

	NiAVObject* AIProcess::GetWeaponNode(const BSTSmartPointer<BipedAnim>& a_biped) const
	{
#ifdef SKYRIM_SUPPORT_AE
		if (!middleHigh) {
			return nullptr;
		}
		if (!a_biped) {
			return middleHigh->unk148;
		}
		if (!a_biped->root) {
			return nullptr;
		}
		return a_biped->root->GetObjectByName(FixedStrings::GetSingleton()->weapon);
#else
		using func_t = decltype(&AIProcess::GetWeaponNode);
		static REL::Relocation<func_t> func{ REL::ID(38798) };  // AIProcess::GetWeaponNode, SE 0x67B170
		return func(this, a_biped);
#endif
	}

	ObjectRefHandle AIProcess::GetOccupiedFurniture() const
	{
		if (middleHigh) {
			return middleHigh->occupiedFurniture;
		} else {
			return {};
		}
	}

	float AIProcess::GetRegenDelay(ActorValue a_actorValue) const
	{
		if (high) {
			switch (a_actorValue) {
			case ActorValue::kHealth:
				return high->healthRegenDelay;
			case ActorValue::kMagicka:
				return high->magickaRegenDelay;
			case ActorValue::kStamina:
				return high->staminaRegenDelay;
			default:
				break;
			}
		}
		return 0.0f;
	}

	TESPackage* AIProcess::GetRunningPackage() const
	{
		TESPackage* package = nullptr;
		if (middleHigh) {
			package = middleHigh->runOncePackage.package;
		}
		if (!package) {
			package = currentPackage.package;
		}
		return package;
	}

	NiAVObject* AIProcess::GetTorchNode(const BSTSmartPointer<BipedAnim>& a_biped) const
	{
		if (middleHigh && a_biped && a_biped->root) {
			return a_biped->root->GetObjectByName(FixedStrings::GetSingleton()->shield);
		}

		return nullptr;
	}

	Actor* AIProcess::GetUserData() const
	{
		const auto torsoNode = middleHigh ? middleHigh->torsoNode : nullptr;
		const auto userData = torsoNode ? torsoNode->GetUserData() : nullptr;

		return userData ? userData->As<Actor>() : nullptr;
	}

	float AIProcess::GetVoiceRecoveryTime() const
	{
		return high ? high->voiceRecoveryTime : 0.0f;
	}

	bool AIProcess::InHighProcess() const
	{
		switch (*processLevel) {
		case PROCESS_TYPE::kHigh:
			return true;
		default:
			return false;
		}
	}

	bool AIProcess::InMiddleHighProcess() const
	{
		switch (*processLevel) {
		case PROCESS_TYPE::kHigh:
		case PROCESS_TYPE::kMiddleHigh:
			return true;
		default:
			return false;
		}
	}

	bool AIProcess::InMiddleLowProcess() const
	{
		switch (*processLevel) {
		case PROCESS_TYPE::kHigh:
		case PROCESS_TYPE::kMiddleHigh:
		case PROCESS_TYPE::kMiddleLow:
			return true;
		default:
			return false;
		}
	}

	bool AIProcess::InLowProcess() const
	{
		switch (*processLevel) {
		case PROCESS_TYPE::kHigh:
		case PROCESS_TYPE::kMiddleHigh:
		case PROCESS_TYPE::kMiddleLow:
		case PROCESS_TYPE::kLow:
			return true;
		default:
			return false;
		}
	}

	bool AIProcess::IsArrested() const
	{
		return high && high->arrested;
	}

	bool AIProcess::IsGhost() const
	{
		return cachedValues && cachedValues->flags.all(CachedValues::Flags::kActorIsGhost);
	}

	bool AIProcess::IsInCommandState() const
	{
		return high && high->inCommandState;
	}

	void AIProcess::KnockExplosion(Actor* a_actor, const NiPoint3& a_location, float a_magnitude)
	{
		using func_t = decltype(&AIProcess::KnockExplosion);
		static REL::Relocation<func_t> func{ RELOCATION_ID(38858, 39895) };
		return func(this, a_actor, a_location, a_magnitude);
	}

	void AIProcess::KnockParalyze(Actor* a_actor)
	{
		using func_t = decltype(&AIProcess::KnockParalyze);
		static REL::Relocation<func_t> func{ RELOCATION_ID(38857, 39894) };
		return func(this, a_actor);
	}

	bool AIProcess::PlayIdle(Actor* a_actor, TESIdleForm* a_idle, TESObjectREFR* a_target)
	{
		return SetupSpecialIdle(a_actor, DEFAULT_OBJECT::kActionIdle, a_idle, true, false, a_target);
	}

	void AIProcess::RandomlyPlaySpecialIdles(Actor* a_actor)
	{
		using func_t = decltype(&AIProcess::RandomlyPlaySpecialIdles);
		static REL::Relocation<func_t> func{ RELOCATION_ID(38308, 39281) };
		return func(this, a_actor);
	}

	void AIProcess::SetActorsDetectionEvent(Actor* a_actor, const NiPoint3& a_location, std::int32_t a_soundLevel, TESObjectREFR* a_ref)
	{
		using func_t = decltype(&AIProcess::SetActorsDetectionEvent);
		static REL::Relocation<func_t> func{ RELOCATION_ID(38311, 39286) };
		return func(this, a_actor, a_location, a_soundLevel, a_ref);
	}

	void AIProcess::SetArrested(bool a_arrested)
	{
		if (high) {
			high->arrested = a_arrested;
		}
	}

	void AIProcess::SetCachedHeight(float a_height)
	{
		if (high) {
			high->cachedActorHeight = a_height;
		}
	}

	void AIProcess::SetHeadtrackTarget(Actor* a_owner, NiPoint3& a_targetPosition)
	{
		using func_t = decltype(&AIProcess::SetHeadtrackTarget);
		static REL::Relocation<func_t> func{ RELOCATION_ID(38850, 39887) };
		return func(this, a_owner, a_targetPosition);
	}

	void AIProcess::Set3DUpdateFlag(RESET_3D_FLAGS a_flags)
	{
		if (middleHigh) {
			middleHigh->update3DModel.set(a_flags);
		}
	}

	void AIProcess::SetRunOncePackage(TESPackage* a_package, Actor* a_actor)
	{
		using func_t = decltype(&AIProcess::SetRunOncePackage);
		static REL::Relocation<func_t> func{ RELOCATION_ID(38819, 39849) };
		return func(this, a_package, a_actor);
	}

	bool AIProcess::SetupSpecialIdle(Actor* a_actor, DEFAULT_OBJECT a_action, TESIdleForm* a_idle, bool a_arg5, bool a_arg6, TESObjectREFR* a_target)
	{
		using func_t = decltype(&AIProcess::SetupSpecialIdle);
		static REL::Relocation<func_t> func{ RELOCATION_ID(38290, 39256) };
		return func(this, a_actor, a_action, a_idle, a_arg5, a_arg6, a_target);
	}

	void AIProcess::StopCurrentIdle(Actor* a_actor, bool a_forceIdleStop)
	{
		using func_t = decltype(&AIProcess::StopCurrentIdle);
		static REL::Relocation<func_t> func{ RELOCATION_ID(38291, 39257) };
		return func(this, a_actor, a_forceIdleStop);
	}

	void AIProcess::Update3DModel(Actor* a_actor)
	{
		Update3DModel_Impl(a_actor);
		const SKSE::NiNodeUpdateEvent event{ a_actor };
		auto                          source = SKSE::GetNiNodeUpdateEventSource();
		if (source) {
			source->SendEvent(std::addressof(event));
		}
	}

	void AIProcess::Update3DModel_Impl(Actor* a_actor)
	{
		using func_t = decltype(&AIProcess::Update3DModel_Impl);
		static REL::Relocation<func_t> func{ RELOCATION_ID(38404, 39395) };
		return func(this, a_actor);
	}

	void AIProcess::UpdateRegenDelay(ActorValue a_actorValue, float a_regenDelay)
	{
		if (high) {
			switch (a_actorValue) {
			case ActorValue::kHealth:
				high->healthRegenDelay = a_regenDelay;
				break;
			case ActorValue::kMagicka:
				high->magickaRegenDelay = a_regenDelay;
				break;
			case ActorValue::kStamina:
				high->staminaRegenDelay = a_regenDelay;
				break;
			default:
				break;
			}
		}
	}
}
