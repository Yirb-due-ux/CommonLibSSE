#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkbModifier.h"

// The two modifiers associated with activation and deactivation.
namespace RE
{
	// SE 1.5.97 D21B0 registers members at 1736490.
	class BSModifyOnceModifier : public hkbModifier
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSModifyOnceModifier;
		inline static constexpr auto VTABLE = VTABLE_BSModifyOnceModifier;

		BSModifyOnceModifier(const BSModifyOnceModifier&) = delete;
		BSModifyOnceModifier& operator=(const BSModifyOnceModifier&) = delete;
		~BSModifyOnceModifier() override;  // 00

		alignas(16) hkbModifier* pOnActivateModifier;    // 50
		std::uint8_t pad58[8];                           // 58
		alignas(16) hkbModifier* pOnDeactivateModifier;  // 60
		std::uint8_t pad68[8];                           // 68
	};
	static_assert(offsetof(BSModifyOnceModifier, pOnActivateModifier) == 0x50);
	static_assert(offsetof(BSModifyOnceModifier, pOnDeactivateModifier) == 0x60);
	static_assert(alignof(BSModifyOnceModifier) == 0x10);
	static_assert(sizeof(BSModifyOnceModifier) == 0x70);
}
#endif
