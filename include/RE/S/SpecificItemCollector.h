#pragma once

#include "RE/H/hkpClosestRayHitCollector.h"

#include "RE/C/CFilter.h"

namespace RE
{
	class SpecificItemCollector : public hkpClosestRayHitCollector
	{
	public:
		inline static constexpr auto RTTI = RTTI_SpecificItemCollector;
		inline static constexpr auto VTABLE = VTABLE_SpecificItemCollector;

		// override (hkpClosestRayHitCollector)
		void AddRayHit(const hkpCdBody& a_body, const hkpShapeRayCastCollectorOutput& a_hitInfo) override;  // SE 00

		~SpecificItemCollector() override;  // SE 01

		// members
		CFilter filter;  // 70
#ifndef SKYRIM_SUPPORT_AE
		float minHitFraction{ 0.0F };  // 74 - native AddRayHit skips hits below this fraction
#endif
	};
#ifndef SKYRIM_SUPPORT_AE
	static_assert(offsetof(SpecificItemCollector, filter) == 0x70);
	static_assert(offsetof(SpecificItemCollector, minHitFraction) == 0x74);
#endif
	static_assert(sizeof(SpecificItemCollector) == 0x80);
}
