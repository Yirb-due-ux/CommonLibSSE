#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkbModifierWrapper.h"

// Activates and deactivates the wrapped modifier in response to events.
namespace RE
{
	// SE 1.5.97 C41A0 registers members at 1707C70.
	class hkbEventDrivenModifier : public hkbModifierWrapper
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbEventDrivenModifier;
		inline static constexpr auto VTABLE = VTABLE_hkbEventDrivenModifier;

		hkbEventDrivenModifier(const hkbEventDrivenModifier&) = delete;
		hkbEventDrivenModifier& operator=(const hkbEventDrivenModifier&) = delete;
		~hkbEventDrivenModifier() override;  // 00

		std::int32_t activateEventId;    // 58
		std::int32_t deactivateEventId;  // 5C
		bool         activeByDefault;    // 60
		bool         isActive;           // 61
		std::uint8_t pad62[6];           // 62
	};
	static_assert(offsetof(hkbEventDrivenModifier, activateEventId) == 0x58);
	static_assert(offsetof(hkbEventDrivenModifier, deactivateEventId) == 0x5C);
	static_assert(offsetof(hkbEventDrivenModifier, activeByDefault) == 0x60);
	static_assert(offsetof(hkbEventDrivenModifier, isActive) == 0x61);
	static_assert(sizeof(hkbEventDrivenModifier) == 0x68);
}
#endif
