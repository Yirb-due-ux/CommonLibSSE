#pragma once

#include "RE/A/AITimer.h"
#include "RE/B/BSAtomic.h"
#include "RE/B/BSPointerHandle.h"
#include "RE/B/BSTArray.h"
#ifndef SKYRIM_SUPPORT_AE
#	include "RE/C/CombatAimController.h"
#	include "RE/C/CombatArea.h"
#	include "RE/C/CombatBlackboard.h"
#	include "RE/C/CombatGroup.h"
#	include "RE/C/CombatTargetSelector.h"
#endif
#include "RE/C/CombatState.h"
#include "RE/N/NiSmartPointer.h"

namespace RE
{
#ifdef SKYRIM_SUPPORT_AE
	class CombatAimController;
#endif
	class CombatAreaStandard;
	class CombatBehaviorController;
	class CombatBlackboard;
	class CombatGroup;
	class CombatInventory;
	class CombatTargetSelectorStandard;
	class CombatState;
	class TESCombatStyle;

	class CombatController
	{
	public:
#ifndef SKYRIM_SUPPORT_AE
		[[nodiscard]] bool IsCombatTarget(Actor* a_actor) const
		{
			return combatGroup && combatGroup->IsTarget(a_actor);  // SE 0x4FDBD0
		}

		[[nodiscard]] bool IsSearching() const noexcept
		{
			return combatGroup && combatGroup->IsSearching();  // SE 0x4FDE20
		}

		// Requires live combatants and the game update context. Can update aim and shared filters.
		// Tests a candidate attacker position. Even a failed physics pick can report clear.
		[[nodiscard]] bool CheckLOS(const NiPoint3& a_attackerPosition) const
		{
			using func_t = decltype(&CombatController::CheckLOS);
			static REL::Relocation<func_t> func{ REL::ID(32507) };  // CombatController::CheckLOS, SE 0x4FF5B0
			return func(this, a_attackerPosition);
		}

		// This checks actor position and radius. It does not compare world spaces.
		[[nodiscard]] bool CheckCombatArea(Actor& a_actor) const
		{
			using func_t = decltype(&CombatController::CheckCombatArea);
			static REL::Relocation<func_t> func{ REL::ID(32508) };  // CombatController::CheckCombatArea, SE 0x4FF740
			return func(this, a_actor);
		}

		// Returns true when no area is active. Otherwise checks only the space and sphere overlap.
		[[nodiscard]] bool CheckMovement(const BGSWorldLocation& a_location, float a_radius) const
		{
			using func_t = decltype(&CombatController::CheckMovement);
			static REL::Relocation<func_t> func{ REL::ID(32512) };  // CombatController::CheckMovement, SE 0x4FFA60
			return func(this, a_location, a_radius);
		}

		// Call during combat updates with a live attacker, a positive finite prediction speed and a
		// separate destination with nonzero displacement. Even failure can overwrite the destination.
		// A negative minimum rejects area misses and predicted collisions, even at the endpoint.
		// Unobstructed paths need not reach the minimum.
		[[nodiscard]] bool CheckStraightPath(NiPoint3& a_destination, float a_speed, float a_minDistance = -1.0f) const
		{
			using func_t = decltype(&CombatController::CheckStraightPath);
			static REL::Relocation<func_t> func{ REL::ID(32513) };  // CombatController::CheckStraightPath, SE 0x4FFA90
			return func(this, a_destination, a_speed, a_minDistance);
		}

		// Both target checks require a live target and blackboard during combat updates.
		// Area rejection overwrites TargetUnreachableDistance with the radius. Success leaves it alone.
		[[nodiscard]] bool CheckTargetReachable(float a_radius)
		{
			using func_t = decltype(&CombatController::CheckTargetReachable);
			static REL::Relocation<func_t> func{ REL::ID(32514) };  // CombatController::CheckTargetReachable, SE 0x4FFC10
			return func(this, a_radius);
		}

		// Rejects radii below the shared threshold before testing the target against the current area.
		// Neither target check performs a path search.
		[[nodiscard]] bool IsTargetReachable(float a_radius) const
		{
			using func_t = decltype(&CombatController::IsTargetReachable);
			static REL::Relocation<func_t> func{ REL::ID(32515) };  // CombatController::IsTargetReachable, SE 0x4FFD40
			return func(this, a_radius);
		}

		// Visits every area. The attacker, target and inventory must still be live.
		// The reference update timer is independent and can still defer a center change.
		void ForceUpdateCombatArea()
		{
			using func_t = decltype(&CombatController::ForceUpdateCombatArea);
			static REL::Relocation<func_t> func{ REL::ID(32509) };  // CombatController::ForceUpdateCombatArea, SE 0x4FF7C0
			func(this);
		}

		// Use during combat while the attacker and the selected area's controller are live.
		// True allows the request to proceed even if its search sphere was left unchanged.
		[[nodiscard]] bool SetupPathingRequest(CombatPathingRequest& a_request) const
		{
			using func_t = decltype(&CombatController::SetupPathingRequest);
			static REL::Relocation<func_t> func{ REL::ID(32516) };  // CombatController::SetupPathingRequest, SE 0x4FFED0
			return func(this, a_request);
		}

		// The output stays unchanged when the controller has no current aim.
		[[nodiscard]] bool GetAimLocation(NiPoint3& a_location) const
		{
			using func_t = decltype(&CombatController::GetAimLocation);
			static REL::Relocation<func_t> func{ REL::ID(32504) };  // CombatController::GetAimLocation, SE 0x4FF480
			return func(this, a_location);
		}

		// Matches by pointer identity. A successful read can clear aim flag 6.
		[[nodiscard]] bool GetAimLocationForSource(const void* a_source, NiPoint3& a_location)
		{
			using func_t = decltype(&CombatController::GetAimLocationForSource);
			static REL::Relocation<func_t> func{ REL::ID(32505) };  // CombatController::GetAimLocationForSource, SE 0x4FF4B0
			return func(this, a_source, a_location);
		}

		// A matching aim controller may fall back to its owner's target handle.
		[[nodiscard]] ActorHandle GetAimTarget(const void* a_source) const
		{
			using func_t = ActorHandle*(const CombatController*, ActorHandle*, const void*);
			static REL::Relocation<func_t> func{ REL::ID(32506) };  // CombatController::GetAimTarget, SE 0x4FF510
			ActorHandle                    result{};
			func(this, std::addressof(result), a_source);
			return result;
		}
#endif

		[[nodiscard]] bool IsFleeing() const
		{
#ifdef SKYRIM_SUPPORT_AE
			return state->isFleeing;
#else
			return state && state->isFleeing;
#endif
		}

		// members
		CombatGroup*                   combatGroup;           // 00
		CombatState*                   state;                 // 08
		CombatInventory*               inventory;             // 10
		CombatBlackboard*              blackboard;            // 18
		CombatBehaviorController*      behaviorController;    // 20
		ActorHandle                    attackerHandle;        // 28
		ActorHandle                    targetHandle;          // 2C
		ActorHandle                    previousTargetHandle;  // 30
		std::uint8_t                   unk34;                 // 34
		bool                           startedCombat;         // 35
		std::uint8_t                   unk36;                 // 36
		std::uint8_t                   unk37;                 // 37
		TESCombatStyle*                combatStyle;           // 38
		bool                           stoppedCombat;         // 40
		bool                           unk41;                 // 41 - isbeingMeleeAttacked?
		bool                           ignoringCombat;        // 42
		bool                           inactive;              // 43
		AITimer                        unk44;                 // 44
		float                          lowMovementDelta;      // 4C
		BSTArray<CombatAimController*> aimControllers;        // 50 - non-owning registry
#ifdef SKYRIM_SUPPORT_AE
		mutable BSSpinLock aimControllerLock;  // 68
#endif
#ifdef SKYRIM_SUPPORT_AE
		CombatAimController* currentAimController;   // 68
		CombatAimController* previousAimController;  // 70
#else
		CombatAimController* currentAimController;    // 68 - selected by priority at +34
		CombatAimController* secondaryAimController;  // 70 - independently selected by priority at +38
#endif
#ifdef SKYRIM_SUPPORT_AE
		BSTArray<CombatAreaStandard*>           areas;                   // 78
		CombatAreaStandard*                     currentArea;             // 90
		BSTArray<CombatTargetSelectorStandard*> targetSelectors;         // 98
		CombatTargetSelectorStandard*           currentTargetSelector;   // B0
		CombatTargetSelectorStandard*           previousTargetSelector;  // B8
#else
		BSTArray<NiPointer<CombatArea>> areas;                   // 78
		CombatArea*                     currentArea;             // 90 - borrowed from areas, can be null until the next selection
		BSTArray<CombatTargetSelector*> targetSelectors;         // 98 - non-owning registrations
		NiPointer<CombatTargetSelector> defaultTargetSelector;   // B0
		CombatTargetSelector*           selectedTargetSelector;  // B8 - borrowed, set when a selector returns a nonzero handle
#endif
		std::uint32_t    handleCount;     // C0
		std::int32_t     unkC4;           // C4
		NiPointer<Actor> cachedAttacker;  // C8 - attackerHandle
		NiPointer<Actor> cachedTarget;    // D0 - targetHandle
	};
#ifndef SKYRIM_SUPPORT_AE
	static_assert(offsetof(CombatController, combatGroup) == 0x00);
	static_assert(offsetof(CombatController, state) == 0x08);
	static_assert(offsetof(CombatController, inventory) == 0x10);
	static_assert(offsetof(CombatController, blackboard) == 0x18);
	static_assert(offsetof(CombatController, attackerHandle) == 0x28);
	static_assert(offsetof(CombatController, targetHandle) == 0x2C);
	static_assert(offsetof(CombatController, combatStyle) == 0x38);
	static_assert(offsetof(CombatController, aimControllers) == 0x50);
	static_assert(offsetof(CombatController, currentAimController) == 0x68);
	static_assert(offsetof(CombatController, secondaryAimController) == 0x70);
	static_assert(offsetof(CombatController, areas) == 0x78);
	static_assert(offsetof(CombatController, currentArea) == 0x90);
	static_assert(offsetof(CombatController, targetSelectors) == 0x98);
	static_assert(offsetof(CombatController, defaultTargetSelector) == 0xB0);
	static_assert(offsetof(CombatController, selectedTargetSelector) == 0xB8);
	static_assert(offsetof(CombatController, handleCount) == 0xC0);
	static_assert(offsetof(CombatController, cachedAttacker) == 0xC8);
	static_assert(offsetof(CombatController, cachedTarget) == 0xD0);
	static_assert(sizeof(CombatController) == 0xD8);
#else
	static_assert(sizeof(CombatController) == 0xE0);
#endif
}
