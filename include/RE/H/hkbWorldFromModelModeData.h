#pragma once

#ifndef SKYRIM_SUPPORT_AE

// Bone selection and reference frame mode for ragdoll control.
namespace RE
{
	// SE 1.5.97 C94A0 registers members at 1DFA070.
	struct hkbWorldFromModelModeData
	{
		enum class WorldFromModelMode : std::int8_t
		{
			kUseOld = 0,
			kUseInput = 1,
			kCompute = 2,
			kNone = 3,
			kRagdoll = 4
		};

		std::int16_t       poseMatchingBone0;  // 00
		std::int16_t       poseMatchingBone1;  // 02
		std::int16_t       poseMatchingBone2;  // 04
		WorldFromModelMode mode;               // 06
		std::uint8_t       pad07[1];           // 07
	};
	static_assert(offsetof(hkbWorldFromModelModeData, poseMatchingBone0) == 0x00);
	static_assert(offsetof(hkbWorldFromModelModeData, poseMatchingBone1) == 0x02);
	static_assert(offsetof(hkbWorldFromModelModeData, poseMatchingBone2) == 0x04);
	static_assert(offsetof(hkbWorldFromModelModeData, mode) == 0x06);
	static_assert(sizeof(hkbWorldFromModelModeData) == 0x08);
}
#endif
