#pragma once

#include "RE/H/hkRefPtr.h"
#include "RE/H/hkReferencedObject.h"
#include "RE/H/hkVector4.h"
#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkbTransitionEffect.h"
#endif

namespace RE
{
	class hkbProjectStringData;

	class hkbProjectData : public hkReferencedObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbProjectData;
		inline static constexpr auto VTABLE = VTABLE_hkbProjectData;

		// members
		hkVector4                      worldUpWS;   // 10
		hkRefPtr<hkbProjectStringData> stringData;  // 20
#ifndef SKYRIM_SUPPORT_AE
		REX::EnumSet<hkbTransitionEffect::EventMode, std::int8_t> defaultEventMode;  // 28 - SE 1DFA690
#else
		std::uint8_t defaultEventNode;  // 28 (hkEnum<hkbTransitionEffect::EventMode, hkInt8>)
#endif
	};
#ifndef SKYRIM_SUPPORT_AE
	static_assert(offsetof(hkbProjectData, defaultEventMode) == 0x28);
	static_assert(sizeof(hkbProjectData::defaultEventMode) == 1);
#endif
	static_assert(sizeof(hkbProjectData) == 0x30);
}
