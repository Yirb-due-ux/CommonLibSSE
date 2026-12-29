#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkArray.h"
#	include "RE/H/hkbGenerator.h"

// Generator selection by bone.
namespace RE
{
	class BSBoneSwitchGeneratorBoneData;

	// SE 1.5.97 D13C0 registers members at 1735D00.
	class BSBoneSwitchGenerator : public hkbGenerator
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSBoneSwitchGenerator;
		inline static constexpr auto VTABLE = VTABLE_BSBoneSwitchGenerator;

		BSBoneSwitchGenerator(const BSBoneSwitchGenerator&) = delete;
		BSBoneSwitchGenerator& operator=(const BSBoneSwitchGenerator&) = delete;
		~BSBoneSwitchGenerator() override;  // 00

		std::uint8_t pad48[8];                              // 48
		alignas(16) hkbGenerator* pDefaultGenerator;        // 50
		hkArray<BSBoneSwitchGeneratorBoneData*> ChildrenA;  // 58
		std::uint8_t                            pad68[8];   // 68
	};
	static_assert(offsetof(BSBoneSwitchGenerator, pDefaultGenerator) == 0x50);
	static_assert(offsetof(BSBoneSwitchGenerator, ChildrenA) == 0x58);
	static_assert(alignof(BSBoneSwitchGenerator) == 0x10);
	static_assert(sizeof(BSBoneSwitchGenerator) == 0x70);
}
#endif
