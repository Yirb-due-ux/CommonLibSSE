#pragma once

#include <cstddef>

// The handler arbiter lends both records to each agent for the duration of the update.
namespace RE
{
	struct MovementHandlerOutputDataSmallDelta;
	struct MovementHandlerUpdateDataSmallDelta;

	struct MovementHandlerAgentUpdateDataSmallDelta
	{
		constexpr MovementHandlerAgentUpdateDataSmallDelta(MovementHandlerUpdateDataSmallDelta& a_updateData, MovementHandlerOutputDataSmallDelta& a_output) noexcept :
			updateData(&a_updateData),
			output(&a_output)
		{}

		MovementHandlerUpdateDataSmallDelta* updateData;  // 00
		MovementHandlerOutputDataSmallDelta* output;      // 08
	};
	static_assert(sizeof(MovementHandlerAgentUpdateDataSmallDelta) == 0x10);
	static_assert(offsetof(MovementHandlerAgentUpdateDataSmallDelta, output) == 0x8);
}
