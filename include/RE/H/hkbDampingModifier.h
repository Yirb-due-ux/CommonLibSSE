#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkVector4.h"
#	include "RE/H/hkbModifier.h"

// Scalar and vector damping gains and accumulated errors.
namespace RE
{
	// SE 1.5.97 C38A0 registers members at 170A0E0.
	class hkbDampingModifier : public hkbModifier
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbDampingModifier;
		inline static constexpr auto VTABLE = VTABLE_hkbDampingModifier;

		hkbDampingModifier(const hkbDampingModifier&) = delete;
		hkbDampingModifier& operator=(const hkbDampingModifier&) = delete;
		~hkbDampingModifier() override;  // 00

		float        kP;                   // 50
		float        kI;                   // 54
		float        kD;                   // 58
		bool         enableScalarDamping;  // 5C
		bool         enableVectorDamping;  // 5D
		std::uint8_t pad5E[2];             // 5E
		float        rawValue;             // 60
		float        dampedValue;          // 64
		std::uint8_t pad68[8];             // 68
		hkVector4    rawVector;            // 70
		hkVector4    dampedVector;         // 80
		hkVector4    vecErrorSum;          // 90
		hkVector4    vecPreviousError;     // A0
		float        errorSum;             // B0
		float        previousError;        // B4
		std::uint8_t padB8[8];             // B8
	};
	static_assert(offsetof(hkbDampingModifier, kP) == 0x50);
	static_assert(offsetof(hkbDampingModifier, kI) == 0x54);
	static_assert(offsetof(hkbDampingModifier, kD) == 0x58);
	static_assert(offsetof(hkbDampingModifier, enableScalarDamping) == 0x5C);
	static_assert(offsetof(hkbDampingModifier, enableVectorDamping) == 0x5D);
	static_assert(offsetof(hkbDampingModifier, rawValue) == 0x60);
	static_assert(offsetof(hkbDampingModifier, dampedValue) == 0x64);
	static_assert(offsetof(hkbDampingModifier, rawVector) == 0x70);
	static_assert(offsetof(hkbDampingModifier, dampedVector) == 0x80);
	static_assert(offsetof(hkbDampingModifier, vecErrorSum) == 0x90);
	static_assert(offsetof(hkbDampingModifier, vecPreviousError) == 0xA0);
	static_assert(offsetof(hkbDampingModifier, errorSum) == 0xB0);
	static_assert(offsetof(hkbDampingModifier, previousError) == 0xB4);
	static_assert(alignof(hkbDampingModifier) == 0x10);
	static_assert(sizeof(hkbDampingModifier) == 0xC0);
}
#endif
