#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkbEventProperty.h"
#	include "RE/H/hkbModifier.h"

// Three event slots and their previous activation states.
namespace RE
{
	// SE 1.5.97 D1A50 registers members at 1736BF0.
	class BSEventOnFalseToTrueModifier : public hkbModifier
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSEventOnFalseToTrueModifier;
		inline static constexpr auto VTABLE = VTABLE_BSEventOnFalseToTrueModifier;

		BSEventOnFalseToTrueModifier(const BSEventOnFalseToTrueModifier&) = delete;
		BSEventOnFalseToTrueModifier& operator=(const BSEventOnFalseToTrueModifier&) = delete;
		~BSEventOnFalseToTrueModifier() override;  // 00

		bool             bEnableEvent1;             // 50
		bool             bVariableToTest1;          // 51
		std::uint8_t     pad52[6];                  // 52
		hkbEventProperty EventToSend1;              // 58
		bool             bEnableEvent2;             // 68
		bool             bVariableToTest2;          // 69
		std::uint8_t     pad6A[6];                  // 6A
		hkbEventProperty EventToSend2;              // 70
		bool             bEnableEvent3;             // 80
		bool             bVariableToTest3;          // 81
		std::uint8_t     pad82[6];                  // 82
		hkbEventProperty EventToSend3;              // 88
		bool             bSlot1ActivatedLastFrame;  // 98
		bool             bSlot2ActivatedLastFrame;  // 99
		bool             bSlot3ActivatedLastFrame;  // 9A
		std::uint8_t     pad9B[5];                  // 9B
	};
	static_assert(offsetof(BSEventOnFalseToTrueModifier, bEnableEvent1) == 0x50);
	static_assert(offsetof(BSEventOnFalseToTrueModifier, bVariableToTest1) == 0x51);
	static_assert(offsetof(BSEventOnFalseToTrueModifier, EventToSend1) == 0x58);
	static_assert(offsetof(BSEventOnFalseToTrueModifier, bEnableEvent2) == 0x68);
	static_assert(offsetof(BSEventOnFalseToTrueModifier, bVariableToTest2) == 0x69);
	static_assert(offsetof(BSEventOnFalseToTrueModifier, EventToSend2) == 0x70);
	static_assert(offsetof(BSEventOnFalseToTrueModifier, bEnableEvent3) == 0x80);
	static_assert(offsetof(BSEventOnFalseToTrueModifier, bVariableToTest3) == 0x81);
	static_assert(offsetof(BSEventOnFalseToTrueModifier, EventToSend3) == 0x88);
	static_assert(offsetof(BSEventOnFalseToTrueModifier, bSlot1ActivatedLastFrame) == 0x98);
	static_assert(offsetof(BSEventOnFalseToTrueModifier, bSlot2ActivatedLastFrame) == 0x99);
	static_assert(offsetof(BSEventOnFalseToTrueModifier, bSlot3ActivatedLastFrame) == 0x9A);
	static_assert(sizeof(BSEventOnFalseToTrueModifier) == 0xA0);
}
#endif
