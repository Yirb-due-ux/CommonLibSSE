#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkArray.h"
#	include "RE/H/hkVector4.h"
#	include "RE/H/hkbEventProperty.h"
#	include "RE/H/hkbModifier.h"

// Look-at targets and the local forward axes of the affected bones.
namespace RE
{
	// SE 1.5.97 D2070 registers members at 1735BB0.
	struct BSLookAtModifierBoneData
	{
		std::int16_t index;              // 00
		std::uint8_t pad02[14];          // 02
		hkVector4    fwdAxisLS;          // 10
		float        limitAngleDegrees;  // 20
		float        onGain;             // 24
		float        offGain;            // 28
		bool         enabled;            // 2C
		std::uint8_t pad2D[3];           // 2D
		hkVector4    currentFwdAxisLS;   // 30
	};
	static_assert(offsetof(BSLookAtModifierBoneData, index) == 0x00);
	static_assert(offsetof(BSLookAtModifierBoneData, fwdAxisLS) == 0x10);
	static_assert(offsetof(BSLookAtModifierBoneData, limitAngleDegrees) == 0x20);
	static_assert(offsetof(BSLookAtModifierBoneData, onGain) == 0x24);
	static_assert(offsetof(BSLookAtModifierBoneData, offGain) == 0x28);
	static_assert(offsetof(BSLookAtModifierBoneData, enabled) == 0x2C);
	static_assert(offsetof(BSLookAtModifierBoneData, currentFwdAxisLS) == 0x30);
	static_assert(alignof(BSLookAtModifierBoneData) == 0x10);
	static_assert(sizeof(BSLookAtModifierBoneData) == 0x40);

	// SE 1.5.97 D20E0 registers members at 1737810.
	class BSLookAtModifier : public hkbModifier
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSLookAtModifier;
		inline static constexpr auto VTABLE = VTABLE_BSLookAtModifier;

		BSLookAtModifier(const BSLookAtModifier&) = delete;
		BSLookAtModifier& operator=(const BSLookAtModifier&) = delete;
		~BSLookAtModifier() override;  // 00

		bool                              lookAtTarget;                // 50
		std::uint8_t                      pad51[7];                    // 51
		hkArray<BSLookAtModifierBoneData> bones;                       // 58
		hkArray<BSLookAtModifierBoneData> eyeBones;                    // 68
		float                             limitAngleDegrees;           // 78
		float                             limitAngleThresholdDegrees;  // 7C
		bool                              continueLookOutsideOfLimit;  // 80
		std::uint8_t                      pad81[3];                    // 81
		float                             onGain;                      // 84
		float                             offGain;                     // 88
		bool                              useBoneGains;                // 8C
		std::uint8_t                      pad8D[3];                    // 8D
		hkVector4                         targetLocation;              // 90
		bool                              targetOutsideLimits;         // A0
		std::uint8_t                      padA1[7];                    // A1
		hkbEventProperty                  targetOutOfLimitEvent;       // A8
		bool                              lookAtCamera;                // B8
		std::uint8_t                      padB9[3];                    // B9
		float                             lookAtCameraX;               // BC
		float                             lookAtCameraY;               // C0
		float                             lookAtCameraZ;               // C4
		float                             timeStep;                    // C8
		bool                              ballBonesValid;              // CC
		std::uint8_t                      padCD[3];                    // CD
		void*                             pSkeletonMemory;             // D0
		std::uint8_t                      padD8[8];                    // D8
	};
	static_assert(offsetof(BSLookAtModifier, lookAtTarget) == 0x50);
	static_assert(offsetof(BSLookAtModifier, bones) == 0x58);
	static_assert(offsetof(BSLookAtModifier, eyeBones) == 0x68);
	static_assert(offsetof(BSLookAtModifier, limitAngleDegrees) == 0x78);
	static_assert(offsetof(BSLookAtModifier, limitAngleThresholdDegrees) == 0x7C);
	static_assert(offsetof(BSLookAtModifier, continueLookOutsideOfLimit) == 0x80);
	static_assert(offsetof(BSLookAtModifier, onGain) == 0x84);
	static_assert(offsetof(BSLookAtModifier, offGain) == 0x88);
	static_assert(offsetof(BSLookAtModifier, useBoneGains) == 0x8C);
	static_assert(offsetof(BSLookAtModifier, targetLocation) == 0x90);
	static_assert(offsetof(BSLookAtModifier, targetOutsideLimits) == 0xA0);
	static_assert(offsetof(BSLookAtModifier, targetOutOfLimitEvent) == 0xA8);
	static_assert(offsetof(BSLookAtModifier, lookAtCamera) == 0xB8);
	static_assert(offsetof(BSLookAtModifier, lookAtCameraX) == 0xBC);
	static_assert(offsetof(BSLookAtModifier, lookAtCameraY) == 0xC0);
	static_assert(offsetof(BSLookAtModifier, lookAtCameraZ) == 0xC4);
	static_assert(offsetof(BSLookAtModifier, timeStep) == 0xC8);
	static_assert(offsetof(BSLookAtModifier, ballBonesValid) == 0xCC);
	static_assert(offsetof(BSLookAtModifier, pSkeletonMemory) == 0xD0);
	static_assert(alignof(BSLookAtModifier) == 0x10);
	static_assert(sizeof(BSLookAtModifier) == 0xE0);
}
#endif
