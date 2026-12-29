#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkbModifier.h"

// Activity flags and inversion settings for five inputs.
namespace RE
{
	// SE 1.5.97 D1ED0 registers members at 17357D0.
	class BSIsActiveModifier : public hkbModifier
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSIsActiveModifier;
		inline static constexpr auto VTABLE = VTABLE_BSIsActiveModifier;

		BSIsActiveModifier(const BSIsActiveModifier&) = delete;
		BSIsActiveModifier& operator=(const BSIsActiveModifier&) = delete;
		~BSIsActiveModifier() override;  // 00

		bool         bIsActive0;      // 50
		bool         bInvertActive0;  // 51
		bool         bIsActive1;      // 52
		bool         bInvertActive1;  // 53
		bool         bIsActive2;      // 54
		bool         bInvertActive2;  // 55
		bool         bIsActive3;      // 56
		bool         bInvertActive3;  // 57
		bool         bIsActive4;      // 58
		bool         bInvertActive4;  // 59
		std::uint8_t pad5A[6];        // 5A
	};
	static_assert(offsetof(BSIsActiveModifier, bIsActive0) == 0x50);
	static_assert(offsetof(BSIsActiveModifier, bInvertActive0) == 0x51);
	static_assert(offsetof(BSIsActiveModifier, bIsActive1) == 0x52);
	static_assert(offsetof(BSIsActiveModifier, bInvertActive1) == 0x53);
	static_assert(offsetof(BSIsActiveModifier, bIsActive2) == 0x54);
	static_assert(offsetof(BSIsActiveModifier, bInvertActive2) == 0x55);
	static_assert(offsetof(BSIsActiveModifier, bIsActive3) == 0x56);
	static_assert(offsetof(BSIsActiveModifier, bInvertActive3) == 0x57);
	static_assert(offsetof(BSIsActiveModifier, bIsActive4) == 0x58);
	static_assert(offsetof(BSIsActiveModifier, bInvertActive4) == 0x59);
	static_assert(sizeof(BSIsActiveModifier) == 0x60);
}
#endif
