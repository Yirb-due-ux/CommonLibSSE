#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkArray.h"
#	include "RE/H/hkQsTransform.h"

namespace RE
{
	class hkaSkeleton;

	class hkaPose
	{
	public:
		enum class Propagate : std::int32_t
		{
			kDontPropagate = 0,
			kPropagate = 1
		};

		// Both calls require a valid bone index. Even a const query can update the model cache.
		[[nodiscard]] const hkQsTransform& GetBoneModelSpace(std::int32_t a_index) const;
		[[nodiscard]] hkQsTransform&       AccessBoneModelSpace(std::int32_t a_index, Propagate a_propagate);

		// members
		const hkaSkeleton*     skeleton;         // 00
		hkArray<hkQsTransform> localPose;        // 08
		hkArray<hkQsTransform> modelPose;        // 18
		hkArray<std::uint32_t> boneFlags;        // 28
		bool                   modelInSync;      // 38
		bool                   localInSync;      // 39
		std::uint8_t           pad3A[6];         // 3A
		hkArray<float>         floatSlotValues;  // 40
	};
	static_assert(offsetof(hkaPose, skeleton) == 0x00);
	static_assert(offsetof(hkaPose, localPose) == 0x08);
	static_assert(offsetof(hkaPose, modelPose) == 0x18);
	static_assert(offsetof(hkaPose, boneFlags) == 0x28);
	static_assert(offsetof(hkaPose, modelInSync) == 0x38);
	static_assert(offsetof(hkaPose, localInSync) == 0x39);
	static_assert(offsetof(hkaPose, floatSlotValues) == 0x40);
	static_assert(sizeof(hkaPose) == 0x50);
}
#endif
