#pragma once

#include <cstddef>

#include "RE/N/NiMatrix3.h"
#include "RE/N/NiPoint3.h"

// A tweener agent returns the translation and rotation for one movement step.
namespace RE
{
	struct MovementTweenerAgentOutputData
	{
		NiPoint3  translation{};  // 00
		NiMatrix3 rotation{};     // 0C
	};
	static_assert(sizeof(MovementTweenerAgentOutputData) == 0x30);
	static_assert(offsetof(MovementTweenerAgentOutputData, rotation) == 0xC);
}
