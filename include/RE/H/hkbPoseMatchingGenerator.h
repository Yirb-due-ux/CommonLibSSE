#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkQuaternion.h"
#	include "RE/H/hkbBlenderGenerator.h"

// Matching and playback state for the ragdoll pose selector.
namespace RE
{
	// SE 1.5.97 C70C0 registers members at 1DF8400.
	class hkbPoseMatchingGenerator : public hkbBlenderGenerator
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbPoseMatchingGenerator;
		inline static constexpr auto VTABLE = VTABLE_hkbPoseMatchingGenerator;

		hkbPoseMatchingGenerator(const hkbPoseMatchingGenerator&) = delete;
		hkbPoseMatchingGenerator& operator=(const hkbPoseMatchingGenerator&) = delete;
		~hkbPoseMatchingGenerator() override;  // 00

		enum class Mode : std::int8_t
		{
			kMatch = 0,
			kPlay = 1
		};

		hkQuaternion worldFromModelRotation;      // A0
		float        blendSpeed;                  // B0
		float        minSpeedToSwitch;            // B4
		float        minSwitchTimeNoError;        // B8
		float        minSwitchTimeFullError;      // BC
		std::int32_t startPlayingEventId;         // C0
		std::int32_t startMatchingEventId;        // C4
		std::int16_t rootBoneIndex;               // C8
		std::int16_t otherBoneIndex;              // CA
		std::int16_t anotherBoneIndex;            // CC
		std::int16_t pelvisIndex;                 // CE
		Mode         mode;                        // D0
		std::uint8_t padD1[3];                    // D1
		std::int32_t currentMatch;                // D4
		std::int32_t bestMatch;                   // D8
		float        timeSinceBetterMatch;        // DC
		float        error;                       // E0
		bool         resetCurrentMatchLocalTime;  // E4
		std::uint8_t padE5[3];                    // E5
		void*        poseMatchingUtility;         // E8
	};
	static_assert(offsetof(hkbPoseMatchingGenerator, worldFromModelRotation) == 0xA0);
	static_assert(offsetof(hkbPoseMatchingGenerator, blendSpeed) == 0xB0);
	static_assert(offsetof(hkbPoseMatchingGenerator, minSpeedToSwitch) == 0xB4);
	static_assert(offsetof(hkbPoseMatchingGenerator, minSwitchTimeNoError) == 0xB8);
	static_assert(offsetof(hkbPoseMatchingGenerator, minSwitchTimeFullError) == 0xBC);
	static_assert(offsetof(hkbPoseMatchingGenerator, startPlayingEventId) == 0xC0);
	static_assert(offsetof(hkbPoseMatchingGenerator, startMatchingEventId) == 0xC4);
	static_assert(offsetof(hkbPoseMatchingGenerator, rootBoneIndex) == 0xC8);
	static_assert(offsetof(hkbPoseMatchingGenerator, otherBoneIndex) == 0xCA);
	static_assert(offsetof(hkbPoseMatchingGenerator, anotherBoneIndex) == 0xCC);
	static_assert(offsetof(hkbPoseMatchingGenerator, pelvisIndex) == 0xCE);
	static_assert(offsetof(hkbPoseMatchingGenerator, mode) == 0xD0);
	static_assert(offsetof(hkbPoseMatchingGenerator, currentMatch) == 0xD4);
	static_assert(offsetof(hkbPoseMatchingGenerator, bestMatch) == 0xD8);
	static_assert(offsetof(hkbPoseMatchingGenerator, timeSinceBetterMatch) == 0xDC);
	static_assert(offsetof(hkbPoseMatchingGenerator, error) == 0xE0);
	static_assert(offsetof(hkbPoseMatchingGenerator, resetCurrentMatchLocalTime) == 0xE4);
	static_assert(offsetof(hkbPoseMatchingGenerator, poseMatchingUtility) == 0xE8);
	static_assert(alignof(hkbPoseMatchingGenerator) == 0x10);
	static_assert(sizeof(hkbPoseMatchingGenerator) == 0xF0);
}
#endif
