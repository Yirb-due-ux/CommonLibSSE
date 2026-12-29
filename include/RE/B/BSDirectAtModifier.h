#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkArray.h"
#	include "RE/H/hkVector4.h"
#	include "RE/H/hkbModifier.h"

// Target and angle limits along the directed bone chain.
namespace RE
{
	// SE 1.5.97 D1710 registers members at 1736E60.
	class BSDirectAtModifier : public hkbModifier
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSDirectAtModifier;
		inline static constexpr auto VTABLE = VTABLE_BSDirectAtModifier;

		BSDirectAtModifier(const BSDirectAtModifier&) = delete;
		BSDirectAtModifier& operator=(const BSDirectAtModifier&) = delete;
		~BSDirectAtModifier() override;  // 00

		bool                  directAtTarget;          // 50
		std::uint8_t          pad51[1];                // 51
		std::int16_t          sourceBoneIndex;         // 52
		std::int16_t          startBoneIndex;          // 54
		std::int16_t          endBoneIndex;            // 56
		float                 limitHeadingDegrees;     // 58
		float                 limitPitchDegrees;       // 5C
		float                 offsetHeadingDegrees;    // 60
		float                 offsetPitchDegrees;      // 64
		float                 onGain;                  // 68
		float                 offGain;                 // 6C
		hkVector4             targetLocation;          // 70
		std::uint32_t         userInfo;                // 80
		bool                  directAtCamera;          // 84
		std::uint8_t          pad85[3];                // 85
		float                 directAtCameraX;         // 88
		float                 directAtCameraY;         // 8C
		float                 directAtCameraZ;         // 90
		bool                  active;                  // 94
		std::uint8_t          pad95[3];                // 95
		float                 currentHeadingOffset;    // 98
		float                 currentPitchOffset;      // 9C
		float                 timeStep;                // A0
		std::uint8_t          padA4[4];                // A4
		void*                 pSkeletonMemory;         // A8
		bool                  hasTarget;               // B0
		std::uint8_t          padB1[15];               // B1
		hkVector4             directAtTargetLocation;  // C0
		hkArray<std::int16_t> boneChainIndices;        // D0
	};
	static_assert(offsetof(BSDirectAtModifier, directAtTarget) == 0x50);
	static_assert(offsetof(BSDirectAtModifier, sourceBoneIndex) == 0x52);
	static_assert(offsetof(BSDirectAtModifier, startBoneIndex) == 0x54);
	static_assert(offsetof(BSDirectAtModifier, endBoneIndex) == 0x56);
	static_assert(offsetof(BSDirectAtModifier, limitHeadingDegrees) == 0x58);
	static_assert(offsetof(BSDirectAtModifier, limitPitchDegrees) == 0x5C);
	static_assert(offsetof(BSDirectAtModifier, offsetHeadingDegrees) == 0x60);
	static_assert(offsetof(BSDirectAtModifier, offsetPitchDegrees) == 0x64);
	static_assert(offsetof(BSDirectAtModifier, onGain) == 0x68);
	static_assert(offsetof(BSDirectAtModifier, offGain) == 0x6C);
	static_assert(offsetof(BSDirectAtModifier, targetLocation) == 0x70);
	static_assert(offsetof(BSDirectAtModifier, userInfo) == 0x80);
	static_assert(offsetof(BSDirectAtModifier, directAtCamera) == 0x84);
	static_assert(offsetof(BSDirectAtModifier, directAtCameraX) == 0x88);
	static_assert(offsetof(BSDirectAtModifier, directAtCameraY) == 0x8C);
	static_assert(offsetof(BSDirectAtModifier, directAtCameraZ) == 0x90);
	static_assert(offsetof(BSDirectAtModifier, active) == 0x94);
	static_assert(offsetof(BSDirectAtModifier, currentHeadingOffset) == 0x98);
	static_assert(offsetof(BSDirectAtModifier, currentPitchOffset) == 0x9C);
	static_assert(offsetof(BSDirectAtModifier, timeStep) == 0xA0);
	static_assert(offsetof(BSDirectAtModifier, pSkeletonMemory) == 0xA8);
	static_assert(offsetof(BSDirectAtModifier, hasTarget) == 0xB0);
	static_assert(offsetof(BSDirectAtModifier, directAtTargetLocation) == 0xC0);
	static_assert(offsetof(BSDirectAtModifier, boneChainIndices) == 0xD0);
	static_assert(alignof(BSDirectAtModifier) == 0x10);
	static_assert(sizeof(BSDirectAtModifier) == 0xE0);
}
#endif
