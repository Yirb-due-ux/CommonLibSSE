#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/A/AITimer.h"

namespace RE
{
	// Borrow through GetCurrentObject only while the search context is bound. Reacquire after stack growth.
	class CombatBehaviorContextSearch
	{
	public:
		[[nodiscard]] std::uint32_t QCurrentSearchPriority() const noexcept { return priority; }

		AITimer       timer;     // 00
		std::uint32_t priority;  // 08 - truncated search score
	};
	static_assert(offsetof(CombatBehaviorContextSearch, priority) == 0x08);
	static_assert(sizeof(CombatBehaviorContextSearch) == 0x0C);
}
#endif
