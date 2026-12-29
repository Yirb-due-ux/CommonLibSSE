#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/B/BSIntrusiveRefCounted.h"

namespace RE
{
	// SE movement parameters are created by the engine and released through virtual slot 00.
	class IMovementParameters : public BSIntrusiveRefCounted
	{
	public:
		inline static constexpr auto RTTI = RTTI_IMovementParameters;
		inline static constexpr auto VTABLE = VTABLE_IMovementParameters;

		IMovementParameters() = delete;
		IMovementParameters(const IMovementParameters&) = delete;
		IMovementParameters& operator=(const IMovementParameters&) = delete;

		virtual ~IMovementParameters() = default;  // 00
												   // Slots 01 through 08 are intentionally opaque.
	};
	static_assert(sizeof(IMovementParameters) == 0x10);
}
#endif
