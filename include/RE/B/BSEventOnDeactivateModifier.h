#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkbEventProperty.h"
#	include "RE/H/hkbModifier.h"

// The event emitted on deactivation.
namespace RE
{
	// SE 1.5.97 D1980 registers members at 17366B0.
	class BSEventOnDeactivateModifier : public hkbModifier
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSEventOnDeactivateModifier;
		inline static constexpr auto VTABLE = VTABLE_BSEventOnDeactivateModifier;

		BSEventOnDeactivateModifier(const BSEventOnDeactivateModifier&) = delete;
		BSEventOnDeactivateModifier& operator=(const BSEventOnDeactivateModifier&) = delete;
		~BSEventOnDeactivateModifier() override;  // 00

		hkbEventProperty event;  // 50
	};
	static_assert(offsetof(BSEventOnDeactivateModifier, event) == 0x50);
	static_assert(sizeof(BSEventOnDeactivateModifier) == 0x60);
}
#endif
