#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkArray.h"
#	include "RE/H/hkbModifier.h"

// A graph node that groups child modifiers.
namespace RE
{
	// SE 1.5.97 C6840 registers members at 17048D0.
	class hkbModifierList : public hkbModifier
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbModifierList;
		inline static constexpr auto VTABLE = VTABLE_hkbModifierList;

		hkbModifierList(const hkbModifierList&) = delete;
		hkbModifierList& operator=(const hkbModifierList&) = delete;
		~hkbModifierList() override;  // 00

		hkArray<hkbModifier*> modifiers;  // 50
	};
	static_assert(offsetof(hkbModifierList, modifiers) == 0x50);
	static_assert(sizeof(hkbModifierList) == 0x60);
}
#endif
