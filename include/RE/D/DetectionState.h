#pragma once

#include "RE/A/ActorLOSLocation.h"

#include "RE/N/NiPoint3.h"
#include "RE/N/NiRefObject.h"

namespace RE
{
	class DetectionState : public NiRefObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_DetectionState;
		inline static constexpr auto VTABLE = VTABLE_DetectionState;

		~DetectionState() override;  // 00

		// members
		std::int32_t level;  // 10
		std::uint8_t unk14;  // 14
#ifdef SKYRIM_SUPPORT_AE
		std::uint8_t unk15;  // 15
		std::uint8_t unk16;  // 16
#else
		std::uint8_t                                hasLOS;       // 15
		REX::Enum<ACTOR_LOS_LOCATION, std::uint8_t> losLocation;  // 16 - can be nonzero even without LOS
#endif
		std::uint8_t pad17;  // 17
#ifdef SKYRIM_SUPPORT_AE
		float    unk18;  // 18
		NiPoint3 unk1C;  // 1C
#else
		float    lastLOSTime;       // 18
		NiPoint3 lastSeenPosition;  // 1C
#endif
		float    unk28;  // 28
		NiPoint3 unk2C;  // 2C
		float    unk38;  // 38
		NiPoint3 unk3C;  // 3C
	};
#ifndef SKYRIM_SUPPORT_AE
	static_assert(offsetof(DetectionState, hasLOS) == 0x15);
	static_assert(offsetof(DetectionState, losLocation) == 0x16);
	static_assert(offsetof(DetectionState, lastLOSTime) == 0x18);
	static_assert(offsetof(DetectionState, lastSeenPosition) == 0x1C);
#endif
	static_assert(sizeof(DetectionState) == 0x48);
}
