#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkArray.h"
#	include "RE/H/hkReferencedObject.h"
#	include "RE/H/hkbEventProperty.h"
#	include "RE/H/hkbModifier.h"

// Event intervals and activation history for the previous frame.
namespace RE
{
	// SE 1.5.97 C4680 registers members at 1DF8E60.
	struct hkbEventRangeData
	{
		enum class EventRangeMode : std::int8_t
		{
			kSendOnEnterRange = 0,
			kSendWhenInRange = 1
		};

		float            upperBound;  // 00
		std::uint8_t     pad04[4];    // 04
		hkbEventProperty event;       // 08
		EventRangeMode   eventMode;   // 18
		std::uint8_t     pad19[7];    // 19
	};
	static_assert(offsetof(hkbEventRangeData, upperBound) == 0x00);
	static_assert(offsetof(hkbEventRangeData, event) == 0x08);
	static_assert(offsetof(hkbEventRangeData, eventMode) == 0x18);
	static_assert(sizeof(hkbEventRangeData) == 0x20);

	// SE 1.5.97 C45B0 registers members at 170A418.
	class hkbEventRangeDataArray : public hkReferencedObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbEventRangeDataArray;
		inline static constexpr auto VTABLE = VTABLE_hkbEventRangeDataArray;

		hkbEventRangeDataArray(const hkbEventRangeDataArray&) = delete;
		hkbEventRangeDataArray& operator=(const hkbEventRangeDataArray&) = delete;
		~hkbEventRangeDataArray() override;  // 00

		hkArray<hkbEventRangeData> eventData;  // 10
	};
	static_assert(offsetof(hkbEventRangeDataArray, eventData) == 0x10);
	static_assert(sizeof(hkbEventRangeDataArray) == 0x20);

	// SE 1.5.97 C4840 registers members at 1703DF0.
	class hkbEventsFromRangeModifier : public hkbModifier
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbEventsFromRangeModifier;
		inline static constexpr auto VTABLE = VTABLE_hkbEventsFromRangeModifier;

		hkbEventsFromRangeModifier(const hkbEventsFromRangeModifier&) = delete;
		hkbEventsFromRangeModifier& operator=(const hkbEventsFromRangeModifier&) = delete;
		~hkbEventsFromRangeModifier() override;  // 00

		float                   inputValue;                // 50
		float                   lowerBound;                // 54
		hkbEventRangeDataArray* eventRanges;               // 58
		hkArray<bool>           wasActiveInPreviousFrame;  // 60
	};
	static_assert(offsetof(hkbEventsFromRangeModifier, inputValue) == 0x50);
	static_assert(offsetof(hkbEventsFromRangeModifier, lowerBound) == 0x54);
	static_assert(offsetof(hkbEventsFromRangeModifier, eventRanges) == 0x58);
	static_assert(offsetof(hkbEventsFromRangeModifier, wasActiveInPreviousFrame) == 0x60);
	static_assert(sizeof(hkbEventsFromRangeModifier) == 0x70);
}
#endif
