#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkbGenerator.h"

// The generator associated with an animation state and its priority.
namespace RE
{
	// SE 1.5.97 D2830 registers members at 1738A60.
	class BSiStateTaggingGenerator : public hkbGenerator
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSiStateTaggingGenerator;
		inline static constexpr auto VTABLE = VTABLE_BSiStateTaggingGenerator;

		BSiStateTaggingGenerator(const BSiStateTaggingGenerator&) = delete;
		BSiStateTaggingGenerator& operator=(const BSiStateTaggingGenerator&) = delete;
		~BSiStateTaggingGenerator() override;  // 00

		std::uint8_t pad48[8];                        // 48
		alignas(16) hkbGenerator* pDefaultGenerator;  // 50
		std::int32_t iStateToSetAs;                   // 58
		std::int32_t iPriority;                       // 5C
	};
	static_assert(offsetof(BSiStateTaggingGenerator, pDefaultGenerator) == 0x50);
	static_assert(offsetof(BSiStateTaggingGenerator, iStateToSetAs) == 0x58);
	static_assert(offsetof(BSiStateTaggingGenerator, iPriority) == 0x5C);
	static_assert(alignof(BSiStateTaggingGenerator) == 0x10);
	static_assert(sizeof(BSiStateTaggingGenerator) == 0x60);
}
#endif
