#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkVector4.h"
#	include "RE/H/hkbModifier.h"

// Rotation rate, local axis and accumulated character angle.
namespace RE
{
	// SE 1.5.97 C7C30 registers members at 1701780.
	class hkbRotateCharacterModifier : public hkbModifier
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbRotateCharacterModifier;
		inline static constexpr auto VTABLE = VTABLE_hkbRotateCharacterModifier;

		hkbRotateCharacterModifier(const hkbRotateCharacterModifier&) = delete;
		hkbRotateCharacterModifier& operator=(const hkbRotateCharacterModifier&) = delete;
		~hkbRotateCharacterModifier() override;  // 00

		float        degreesPerSecond;  // 50
		float        speedMultiplier;   // 54
		std::uint8_t pad58[8];          // 58
		hkVector4    axisOfRotation;    // 60
		float        angle;             // 70
		std::uint8_t pad74[12];         // 74
	};
	static_assert(offsetof(hkbRotateCharacterModifier, degreesPerSecond) == 0x50);
	static_assert(offsetof(hkbRotateCharacterModifier, speedMultiplier) == 0x54);
	static_assert(offsetof(hkbRotateCharacterModifier, axisOfRotation) == 0x60);
	static_assert(offsetof(hkbRotateCharacterModifier, angle) == 0x70);
	static_assert(alignof(hkbRotateCharacterModifier) == 0x10);
	static_assert(sizeof(hkbRotateCharacterModifier) == 0x80);
}
#endif
