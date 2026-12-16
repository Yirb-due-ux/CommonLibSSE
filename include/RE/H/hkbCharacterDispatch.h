#pragma once
#include "RE/H/hkbCharacter.h"
#include "RE/H/hkbCharacterData.h"
#include "RE/H/hkbCharacterSetup.h"
#include "RE/H/hkbCharacterStringData.h"

// SE 1.5.97 hkbCharacter::getName (9FBCF0), hkbCharacterStringData table 1717D58 and destructor A063C0.
namespace RE::hkbCharacterDispatch
{
	enum class StringSlot : std::size_t
	{
		kDestroy = 0,
		kClass = 1,
		kStatistics = 2,
		kCount = 3
	};
	constexpr std::uint32_t freeFixedSize = 4;
	static_assert(offsetof(hkbCharacter, setup) == 0x50);
	static_assert(offsetof(hkbCharacterSetup, data) == 0x40);
	static_assert(offsetof(hkbCharacterData, stringData) == 0x98);
	static_assert(offsetof(hkbCharacterStringData, name) == 0xA0);
	static_assert(offsetof(hkbCharacterStringData, behaviorFilename) == 0xB8);
	static_assert(sizeof(hkbCharacterStringData) == 0xC0);
}
