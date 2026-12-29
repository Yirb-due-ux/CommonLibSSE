#pragma once

#include "RE/H/hkBaseTypes.h"

namespace RE
{
	class hkpCollidable;

	class hkpCollidableCollidableFilter
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkpCollidableCollidableFilter;
		inline static constexpr auto VTABLE = VTABLE_hkpCollidableCollidableFilter;

		virtual ~hkpCollidableCollidableFilter();  // 00

		// add
#ifdef SKYRIM_SUPPORT_AE
		virtual bool IsCollisionEnabled(const hkpCollidable& a_collidableA, const hkpCollidable& a_collidableB) const = 0;  // 01
#else
		virtual hkBool IsCollisionEnabled(const hkpCollidable& a_collidableA, const hkpCollidable& a_collidableB) const = 0;  // 01
#endif
	};
	static_assert(sizeof(hkpCollidableCollidableFilter) == 0x8);
}
