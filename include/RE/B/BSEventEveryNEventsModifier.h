#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkbEventProperty.h"
#	include "RE/H/hkbModifier.h"

// Counts input events before emitting a configured event.
namespace RE
{
	// SE 1.5.97 D18B0 registers members at 1739860.
	class BSEventEveryNEventsModifier : public hkbModifier
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSEventEveryNEventsModifier;
		inline static constexpr auto VTABLE = VTABLE_BSEventEveryNEventsModifier;

		BSEventEveryNEventsModifier(const BSEventEveryNEventsModifier&) = delete;
		BSEventEveryNEventsModifier& operator=(const BSEventEveryNEventsModifier&) = delete;
		~BSEventEveryNEventsModifier() override;  // 00

		hkbEventProperty eventToCheckFor;                     // 50
		hkbEventProperty eventToSend;                         // 60
		std::int8_t      numberOfEventsBeforeSend;            // 70
		std::int8_t      minimumNumberOfEventsBeforeSend;     // 71
		bool             randomizeNumberOfEvents;             // 72
		std::uint8_t     pad73[1];                            // 73
		std::int32_t     numberOfEventsSeen;                  // 74
		std::int8_t      calculatedNumberOfEventsBeforeSend;  // 78
		std::uint8_t     pad79[7];                            // 79
	};
	static_assert(offsetof(BSEventEveryNEventsModifier, eventToCheckFor) == 0x50);
	static_assert(offsetof(BSEventEveryNEventsModifier, eventToSend) == 0x60);
	static_assert(offsetof(BSEventEveryNEventsModifier, numberOfEventsBeforeSend) == 0x70);
	static_assert(offsetof(BSEventEveryNEventsModifier, minimumNumberOfEventsBeforeSend) == 0x71);
	static_assert(offsetof(BSEventEveryNEventsModifier, randomizeNumberOfEvents) == 0x72);
	static_assert(offsetof(BSEventEveryNEventsModifier, numberOfEventsSeen) == 0x74);
	static_assert(offsetof(BSEventEveryNEventsModifier, calculatedNumberOfEventsBeforeSend) == 0x78);
	static_assert(sizeof(BSEventEveryNEventsModifier) == 0x80);
}
#endif
