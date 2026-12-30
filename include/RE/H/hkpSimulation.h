#pragma once

#include "RE/H/hkReferencedObject.h"

namespace RE
{
	class hkpWorld;

	class hkpSimulation : public hkReferencedObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkpSimulation;
		inline static constexpr auto VTABLE = VTABLE_hkpSimulation;

		~hkpSimulation() override;  // 00

		// members
		std::uint64_t unk10;              // 10
		hkpWorld*     world;              // 18
		std::uint32_t unk20;              // 20
		float         currentTime;        // 24
		float         currentPsiTime;     // 28
		float         physicsDeltaTime;   // 2C
		float         simulateUntilTime;  // 30
#ifdef SKYRIM_SUPPORT_AE
		std::uint32_t unk34;  // 34
#else
		float frameMarkerPsiSnap;  // 34 - SE A902D2
#endif
		std::uint32_t previousStepResult;  // 38
		std::uint32_t pad3C;               // 3C
	};
#ifndef SKYRIM_SUPPORT_AE
	static_assert(offsetof(hkpSimulation, frameMarkerPsiSnap) == 0x34);
#endif
	static_assert(sizeof(hkpSimulation) == 0x40);
}
