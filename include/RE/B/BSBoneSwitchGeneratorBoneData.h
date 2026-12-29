#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkbBindable.h"

// Bone weights and generator for a single blend input.
namespace RE
{
	class hkbBoneWeightArray;
	class hkbGenerator;

	// SE 1.5.97 D12F0 registers members at 1737FE0.
	class BSBoneSwitchGeneratorBoneData : public hkbBindable
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSBoneSwitchGeneratorBoneData;
		inline static constexpr auto VTABLE = VTABLE_BSBoneSwitchGeneratorBoneData;

		BSBoneSwitchGeneratorBoneData(const BSBoneSwitchGeneratorBoneData&) = delete;
		BSBoneSwitchGeneratorBoneData& operator=(const BSBoneSwitchGeneratorBoneData&) = delete;
		~BSBoneSwitchGeneratorBoneData() override;  // 00

		alignas(16) hkbGenerator* pGenerator;  // 30
		hkbBoneWeightArray* spBoneWeight;      // 38
	};
	static_assert(offsetof(BSBoneSwitchGeneratorBoneData, pGenerator) == 0x30);
	static_assert(offsetof(BSBoneSwitchGeneratorBoneData, spBoneWeight) == 0x38);
	static_assert(alignof(BSBoneSwitchGeneratorBoneData) == 0x10);
	static_assert(sizeof(BSBoneSwitchGeneratorBoneData) == 0x40);
}
#endif
