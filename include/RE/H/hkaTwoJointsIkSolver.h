#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkQuaternion.h"
#	include "RE/H/hkVector4.h"

namespace RE
{
	class hkaPose;

	class hkaTwoJointsIkSolver
	{
	public:
		struct alignas(0x10) Setup
		{
			std::int16_t firstJointIdx{ -1 };        // 00
			std::int16_t secondJointIdx{ -1 };       // 02
			std::int16_t endBoneIdx{ -1 };           // 04
			std::int16_t firstJointTwistIdx{ -1 };   // 06
			std::int16_t secondJointTwistIdx{ -1 };  // 08
			std::uint8_t pad0A[6]{};
			hkVector4    hingeAxisLS;                // 10
			float        cosineMaxHingeAngle{ -1 };  // 20
			float        cosineMinHingeAngle{ 1 };   // 24
			float        maxKneeAngleDifference{};   // 28 - Skyrim Foot IK control
			float        firstJointIkGain{ 1 };      // 2C
			float        secondJointIkGain{ 1 };     // 30
			float        endJointIkGain{ 1 };        // 34
			std::uint8_t pad38[8]{};
			hkVector4    endTargetMS;                                         // 40
			hkQuaternion endTargetRotationMS{ hkVector4{ 0, 0, 0, 1 } };      // 50
			hkVector4    endBoneOffsetLS;                                     // 60
			hkQuaternion endBoneRotationOffsetLS{ hkVector4{ 0, 0, 0, 1 } };  // 70
			bool         enforceEndPosition{ true };                          // 80
			bool         enforceEndRotation{};                                // 81
			std::uint8_t pad82[14]{};
		};
		static_assert(offsetof(Setup, firstJointIdx) == 0x00);
		static_assert(offsetof(Setup, secondJointIdx) == 0x02);
		static_assert(offsetof(Setup, endBoneIdx) == 0x04);
		static_assert(offsetof(Setup, firstJointTwistIdx) == 0x06);
		static_assert(offsetof(Setup, secondJointTwistIdx) == 0x08);
		static_assert(offsetof(Setup, hingeAxisLS) == 0x10);
		static_assert(offsetof(Setup, cosineMaxHingeAngle) == 0x20);
		static_assert(offsetof(Setup, cosineMinHingeAngle) == 0x24);
		static_assert(offsetof(Setup, maxKneeAngleDifference) == 0x28);
		static_assert(offsetof(Setup, firstJointIkGain) == 0x2C);
		static_assert(offsetof(Setup, secondJointIkGain) == 0x30);
		static_assert(offsetof(Setup, endJointIkGain) == 0x34);
		static_assert(offsetof(Setup, endTargetMS) == 0x40);
		static_assert(offsetof(Setup, endTargetRotationMS) == 0x50);
		static_assert(offsetof(Setup, endBoneOffsetLS) == 0x60);
		static_assert(offsetof(Setup, endBoneRotationOffsetLS) == 0x70);
		static_assert(offsetof(Setup, enforceEndPosition) == 0x80);
		static_assert(offsetof(Setup, enforceEndRotation) == 0x81);
		static_assert(sizeof(Setup) == 0x90);

		static bool Solve(const Setup& a_setup, hkaPose& a_pose);
	};
}
#endif
