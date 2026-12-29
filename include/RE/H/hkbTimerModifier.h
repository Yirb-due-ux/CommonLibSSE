#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkbEventProperty.h"
#	include "RE/H/hkbModifier.h"

// Raises the configured event when elapsed time passes the alarm.
namespace RE
{
	// SE 1.5.97 C8CA0 registers members at 1705670.
	class hkbTimerModifier : public hkbModifier
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbTimerModifier;
		inline static constexpr auto VTABLE = VTABLE_hkbTimerModifier;

		hkbTimerModifier(const hkbTimerModifier&) = delete;
		hkbTimerModifier& operator=(const hkbTimerModifier&) = delete;
		~hkbTimerModifier() override;  // 00

		float            alarmTimeSeconds;  // 50
		std::uint8_t     pad54[4];          // 54
		hkbEventProperty alarmEvent;        // 58
		float            secondsElapsed;    // 68
		std::uint8_t     pad6C[4];          // 6C
	};
	static_assert(offsetof(hkbTimerModifier, alarmTimeSeconds) == 0x50);
	static_assert(offsetof(hkbTimerModifier, alarmEvent) == 0x58);
	static_assert(offsetof(hkbTimerModifier, secondsElapsed) == 0x68);
	static_assert(sizeof(hkbTimerModifier) == 0x70);
}
#endif
