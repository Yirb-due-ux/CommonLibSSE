#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkArray.h"
#	include "RE/H/hkVector4.h"
#	include "RE/H/hkbModifier.h"

// Twist distribution and the chain indices computed on activation.
namespace RE
{
	// SE 1.5.97 C9060 registers members at 1DFA500.
	class hkbTwistModifier : public hkbModifier
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbTwistModifier;
		inline static constexpr auto VTABLE = VTABLE_hkbTwistModifier;

		hkbTwistModifier(const hkbTwistModifier&) = delete;
		hkbTwistModifier& operator=(const hkbTwistModifier&) = delete;
		~hkbTwistModifier() override;  // 00

		enum class SetAngleMethod : std::int8_t
		{
			kLinear = 0,
			kRamped = 1
		};

		enum class RotationAxisCoordinates : std::int8_t
		{
			kModel = 0,
			kLocal = 1
		};

		hkVector4               axisOfRotation;           // 50
		float                   twistAngle;               // 60
		std::int16_t            startBoneIndex;           // 64
		std::int16_t            endBoneIndex;             // 66
		SetAngleMethod          setAngleMethod;           // 68
		RotationAxisCoordinates rotationAxisCoordinates;  // 69
		bool                    isAdditive;               // 6A
		std::uint8_t            pad6B[5];                 // 6B
		hkArray<std::int16_t>   boneChainIndices;         // 70
		hkArray<std::int16_t>   parentBoneIndices;        // 80
	};
	static_assert(offsetof(hkbTwistModifier, axisOfRotation) == 0x50);
	static_assert(offsetof(hkbTwistModifier, twistAngle) == 0x60);
	static_assert(offsetof(hkbTwistModifier, startBoneIndex) == 0x64);
	static_assert(offsetof(hkbTwistModifier, endBoneIndex) == 0x66);
	static_assert(offsetof(hkbTwistModifier, setAngleMethod) == 0x68);
	static_assert(offsetof(hkbTwistModifier, rotationAxisCoordinates) == 0x69);
	static_assert(offsetof(hkbTwistModifier, isAdditive) == 0x6A);
	static_assert(offsetof(hkbTwistModifier, boneChainIndices) == 0x70);
	static_assert(offsetof(hkbTwistModifier, parentBoneIndices) == 0x80);
	static_assert(alignof(hkbTwistModifier) == 0x10);
	static_assert(sizeof(hkbTwistModifier) == 0x90);
}
#endif
