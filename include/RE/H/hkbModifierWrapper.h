#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkbModifier.h"

// Base layout for a modifier that wraps another modifier.
namespace RE
{
	// SE 1.5.97 C6970 registers members at 17050F8.
	class hkbModifierWrapper : public hkbModifier
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbModifierWrapper;
		inline static constexpr auto VTABLE = VTABLE_hkbModifierWrapper;

		hkbModifierWrapper(const hkbModifierWrapper&) = delete;
		hkbModifierWrapper& operator=(const hkbModifierWrapper&) = delete;
		~hkbModifierWrapper() override;  // 00

		hkbModifier* modifier;  // 50
	};
	static_assert(offsetof(hkbModifierWrapper, modifier) == 0x50);
	static_assert(sizeof(hkbModifierWrapper) == 0x58);
}
#endif
