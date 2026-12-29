#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/B/bhkConstraint.h"

namespace RE
{
	// SE 0xDEB170 clones a prismatic constraint with the same storage as bhkConstraint.
	class bhkPrismaticConstraint : public bhkConstraint
	{
	public:
		inline static constexpr auto RTTI = RTTI_bhkPrismaticConstraint;
		inline static constexpr auto Ni_RTTI = NiRTTI_bhkPrismaticConstraint;
		inline static constexpr auto VTABLE = VTABLE_bhkPrismaticConstraint;
	};
	static_assert(sizeof(bhkPrismaticConstraint) == 0x20);
}
#endif
