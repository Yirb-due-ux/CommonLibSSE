#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/B/BSTHashMap.h"
#	include "RE/C/CombatBehaviorStack.h"

namespace RE
{
	// The combat controller owns the blackboard and destroys each live value through its registered key.
	class CombatBlackboardKeyBase;

	class CombatBlackboard
	{
	public:
		enum class Flag : std::uint32_t
		{
			kUsingCover = 1 << 0,
			kHiding = 1 << 1
		};

		CombatBlackboard() = delete;
		CombatBlackboard(const CombatBlackboard&) = delete;
		CombatBlackboard& operator=(const CombatBlackboard&) = delete;
		~CombatBlackboard() = delete;

		// Read during combat updates. Path results can change this threshold. A missing key returns zero.
		[[nodiscard]] float GetTargetUnreachableDistance() const
		{
			using func_t = float(const CombatBlackboard*, const CombatBlackboardKeyBase*);
			static REL::Relocation<func_t>                         getFloat{ REL::ID(32529) };  // CombatBlackboard::GetValue<float>, SE 0x500880
			static REL::Relocation<const CombatBlackboardKeyBase*> key{ REL::ID(509765) };      // TargetUnreachableDistance, SE 0x1DF32B8
			return getFloat(this, key.get());
		}

		// Offsets are in bytes. Adding a value can relocate the entire stack.
		BSTHashMap<const CombatBlackboardKeyBase*, std::uint32_t> stackOffsets;  // 00
		CombatBehaviorStack                                       stack;         // 30
		stl::enumeration<Flag, std::uint32_t>                     flags;         // 40
		std::uint32_t                                             pad44;         // 44
	};
	static_assert(offsetof(CombatBlackboard, stackOffsets) == 0x00);
	static_assert(offsetof(CombatBlackboard, stack) == 0x30);
	static_assert(offsetof(CombatBlackboard, flags) == 0x40);
	static_assert(sizeof(CombatBlackboard) == 0x48);
}
#endif
