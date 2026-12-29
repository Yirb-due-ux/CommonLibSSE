#pragma once

#include <cstddef>

#include "RE/M/MovementVector.h"
#include "RE/N/NiPoint3.h"

// Handler agents pass this timed movement to the tweener. The controller returns a separate 0x1C record.
namespace RE
{
	struct MovementHandlerOutputDataSmallDelta
	{
		MovementVector movementDirection{};  // 00
		NiPoint3       rotationSpeed{};      // 10
		float          deltaTime{ 0.0F };    // 1C
	};
	static_assert(sizeof(MovementHandlerOutputDataSmallDelta) == 0x20);
	static_assert(offsetof(MovementHandlerOutputDataSmallDelta, rotationSpeed) == 0x10);
	static_assert(offsetof(MovementHandlerOutputDataSmallDelta, deltaTime) == 0x1C);
}
