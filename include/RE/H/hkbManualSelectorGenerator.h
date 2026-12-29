#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkArray.h"
#	include "RE/H/hkbGenerator.h"

// Child generators and the requested and current selection indices.
namespace RE
{
	// SE 1.5.97 C6360 registers members at 1708F80.
	class hkbManualSelectorGenerator : public hkbGenerator
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbManualSelectorGenerator;
		inline static constexpr auto VTABLE = VTABLE_hkbManualSelectorGenerator;

		hkbManualSelectorGenerator(const hkbManualSelectorGenerator&) = delete;
		hkbManualSelectorGenerator& operator=(const hkbManualSelectorGenerator&) = delete;
		~hkbManualSelectorGenerator() override;  // 00

		hkArray<hkbGenerator*> generators;              // 48
		std::int8_t            selectedGeneratorIndex;  // 58
		std::int8_t            currentGeneratorIndex;   // 59
		std::uint8_t           pad5A[6];                // 5A
	};
	static_assert(offsetof(hkbManualSelectorGenerator, generators) == 0x48);
	static_assert(offsetof(hkbManualSelectorGenerator, selectedGeneratorIndex) == 0x58);
	static_assert(offsetof(hkbManualSelectorGenerator, currentGeneratorIndex) == 0x59);
	static_assert(sizeof(hkbManualSelectorGenerator) == 0x60);
}
#endif
