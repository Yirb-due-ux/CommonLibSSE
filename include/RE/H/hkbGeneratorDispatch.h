#pragma once
#include "RE/H/hkbModifierGenerator.h"

// SE 1.5.97: single-child dispatch, verified in A27C10/A27D50/A27F60 and A08560.
namespace RE::hkbGeneratorDispatch
{
	enum class Slot : std::size_t
	{
		kDestroy = 0,
		kClass = 1,
		kActivate = 4,
		kUpdate = 5,
		kEvent = 6,
		kDeactivate = 7,
		kMaxChildren = 8,  // SE 0xB68154 tests for exactly one before enumerating a custom generator.
		kChildren = 9,
		kValid = 10,
		kClone = 12,
		kGenerate = 23,
		kRecycle = 24,
		kUpdateSync = 25,
		kCount = 28
	};

	constexpr std::uint32_t freeFixedSize = 4;

	inline hkbModifierGenerator* CopyConstruct(void* a_storage, const hkbModifierGenerator* a_source)
	{
		// SE 0xA27B90. A27D50 supplies the allocated block in RCX and the template in RDX.
		static REL::Relocation<decltype(&CopyConstruct)> copy{ REL::ID(58895) };
		return copy(a_storage, a_source);
	}

	static_assert(offsetof(hkbNode, cloneState) == 0x42);
	static_assert(offsetof(hkbModifierGenerator, generator) == 0x50);
	static_assert(sizeof(hkbModifierGenerator) == 0x58);
}
