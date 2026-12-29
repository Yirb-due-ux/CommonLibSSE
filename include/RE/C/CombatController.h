#pragma once

#include "RE/A/AITimer.h"
#include "RE/B/BSAtomic.h"
#include "RE/B/BSPointerHandle.h"
#include "RE/B/BSTArray.h"
#ifndef SKYRIM_SUPPORT_AE
#	include "RE/C/CombatGroup.h"
#	include "RE/C/CombatTargetSelector.h"
#endif
#include "RE/C/CombatState.h"
#include "RE/N/NiSmartPointer.h"

namespace RE
{
	class CombatAimController;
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

		// The output stays unchanged when the controller has no current aim.
		[[nodiscard]] bool GetAimLocation(NiPoint3& a_location) const
		{
			using func_t = decltype(&CombatController::GetAimLocation);
			static REL::Relocation<func_t> func{ REL::ID(32504) };  // CombatController::GetAimLocation, SE 0x4FF480
			return func(this, a_location);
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
		BSTArray<CombatAimController*> aimControllers;        // 50
#ifdef SKYRIM_SUPPORT_AE
		mutable BSSpinLock aimControllerLock;  // 68
#endif
		CombatAimController*          currentAimController;   // 68
		CombatAimController*          previousAimController;  // 70
		BSTArray<CombatAreaStandard*> areas;                  // 78
		CombatAreaStandard*           currentArea;            // 90
#ifdef SKYRIM_SUPPORT_AE
		BSTArray<CombatTargetSelectorStandard*> targetSelectors;         // 98
		CombatTargetSelectorStandard*           currentTargetSelector;   // B0
		CombatTargetSelectorStandard*           previousTargetSelector;  // B8
#else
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
	static_assert(offsetof(CombatController, attackerHandle) == 0x28);
	static_assert(offsetof(CombatController, targetHandle) == 0x2C);
	static_assert(offsetof(CombatController, combatStyle) == 0x38);
	static_assert(offsetof(CombatController, currentAimController) == 0x68);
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
