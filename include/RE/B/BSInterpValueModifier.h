#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkbModifier.h"

// Source, destination and current interpolation result.
namespace RE
{
	// SE 1.5.97 D1E00 registers members at 1738B70.
	class BSInterpValueModifier : public hkbModifier
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSInterpValueModifier;
		inline static constexpr auto VTABLE = VTABLE_BSInterpValueModifier;

		BSInterpValueModifier(const BSInterpValueModifier&) = delete;
		BSInterpValueModifier& operator=(const BSInterpValueModifier&) = delete;
		~BSInterpValueModifier() override;  // 00

		float        source;    // 50
		float        target;    // 54
		float        result;    // 58
		float        gain;      // 5C
		float        timeStep;  // 60
		std::uint8_t pad64[4];  // 64
	};
	static_assert(offsetof(BSInterpValueModifier, source) == 0x50);
	static_assert(offsetof(BSInterpValueModifier, target) == 0x54);
	static_assert(offsetof(BSInterpValueModifier, result) == 0x58);
	static_assert(offsetof(BSInterpValueModifier, gain) == 0x5C);
	static_assert(offsetof(BSInterpValueModifier, timeStep) == 0x60);
	static_assert(sizeof(BSInterpValueModifier) == 0x68);
}
#endif
