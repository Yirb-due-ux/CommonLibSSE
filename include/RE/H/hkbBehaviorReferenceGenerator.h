#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkStringPtr.h"
#	include "RE/H/hkbGenerator.h"

// Name and runtime graph of a referenced behavior.
namespace RE
{
	class hkbBehaviorGraph;

	// SE 1.5.97 C1D60 registers members at 1706DB0.
	class hkbBehaviorReferenceGenerator : public hkbGenerator
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbBehaviorReferenceGenerator;
		inline static constexpr auto VTABLE = VTABLE_hkbBehaviorReferenceGenerator;

		hkbBehaviorReferenceGenerator(const hkbBehaviorReferenceGenerator&) = delete;
		hkbBehaviorReferenceGenerator& operator=(const hkbBehaviorReferenceGenerator&) = delete;
		~hkbBehaviorReferenceGenerator() override;  // 00

		hkStringPtr       behaviorName;  // 48
		hkbBehaviorGraph* behavior;      // 50
	};
	static_assert(offsetof(hkbBehaviorReferenceGenerator, behaviorName) == 0x48);
	static_assert(offsetof(hkbBehaviorReferenceGenerator, behavior) == 0x50);
	static_assert(sizeof(hkbBehaviorReferenceGenerator) == 0x58);
}
#endif
