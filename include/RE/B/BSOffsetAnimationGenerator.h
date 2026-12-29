#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkArray.h"
#	include "RE/H/hkQsTransform.h"
#	include "RE/H/hkbGenerator.h"

// Clip offsets and affected bones.
namespace RE
{
	// SE 1.5.97 D2280 registers members at 1739550.
	class BSOffsetAnimationGenerator : public hkbGenerator
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSOffsetAnimationGenerator;
		inline static constexpr auto VTABLE = VTABLE_BSOffsetAnimationGenerator;

		BSOffsetAnimationGenerator(const BSOffsetAnimationGenerator&) = delete;
		BSOffsetAnimationGenerator& operator=(const BSOffsetAnimationGenerator&) = delete;
		~BSOffsetAnimationGenerator() override;  // 00

		std::uint8_t pad48[8];                           // 48
		alignas(16) hkbGenerator* pDefaultGenerator;     // 50
		std::uint8_t pad58[8];                           // 58
		alignas(16) hkbGenerator* pOffsetClipGenerator;  // 60
		float                  fOffsetVariable;          // 68
		float                  fOffsetRangeStart;        // 6C
		float                  fOffsetRangeEnd;          // 70
		std::uint8_t           pad74[4];                 // 74
		hkArray<hkQsTransform> BoneOffsetA;              // 78
		hkArray<std::int16_t>  BoneIndexA;               // 88
		float                  fCurrentPercentage;       // 98
		std::uint32_t          iCurrentFrame;            // 9C
		bool                   bZeroOffset;              // A0
		bool                   bOffsetValid;             // A1
		std::uint8_t           padA2[14];                // A2
	};
	static_assert(offsetof(BSOffsetAnimationGenerator, pDefaultGenerator) == 0x50);
	static_assert(offsetof(BSOffsetAnimationGenerator, pOffsetClipGenerator) == 0x60);
	static_assert(offsetof(BSOffsetAnimationGenerator, fOffsetVariable) == 0x68);
	static_assert(offsetof(BSOffsetAnimationGenerator, fOffsetRangeStart) == 0x6C);
	static_assert(offsetof(BSOffsetAnimationGenerator, fOffsetRangeEnd) == 0x70);
	static_assert(offsetof(BSOffsetAnimationGenerator, BoneOffsetA) == 0x78);
	static_assert(offsetof(BSOffsetAnimationGenerator, BoneIndexA) == 0x88);
	static_assert(offsetof(BSOffsetAnimationGenerator, fCurrentPercentage) == 0x98);
	static_assert(offsetof(BSOffsetAnimationGenerator, iCurrentFrame) == 0x9C);
	static_assert(offsetof(BSOffsetAnimationGenerator, bZeroOffset) == 0xA0);
	static_assert(offsetof(BSOffsetAnimationGenerator, bOffsetValid) == 0xA1);
	static_assert(alignof(BSOffsetAnimationGenerator) == 0x10);
	static_assert(sizeof(BSOffsetAnimationGenerator) == 0xB0);
}
#endif
