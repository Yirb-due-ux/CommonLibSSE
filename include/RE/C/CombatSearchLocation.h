#pragma once

#include "RE/A/AITimeStamp.h"
#include "RE/B/BGSWorldLocation.h"

namespace RE
{
	class CombatSearchLocation
	{
	public:
		// members
		BGSWorldLocation loc;        // 00
		AITimeStamp      timestamp;  // 18
#ifdef SKYRIM_SUPPORT_AE
		float unk20;  // 1C
#else
		float score;  // 1C - selection subtracts the elapsed AI time
#endif
	};
#ifndef SKYRIM_SUPPORT_AE
	static_assert(offsetof(CombatSearchLocation, timestamp) == 0x18);
	static_assert(offsetof(CombatSearchLocation, score) == 0x1C);
#endif
	static_assert(sizeof(CombatSearchLocation) == 0x20);
}
