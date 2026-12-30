#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkaAnimation.h"
#	include "RE/H/hkArray.h"
#	include "RE/Offsets_RTTI.h"
#	include "RE/Offsets_VTABLE.h"

namespace RE
{
	// Read-only SE spline identity. The compressed stream remains owned by the animation.
	class hkaSplineCompressedAnimation : public hkaAnimation
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkaSplineCompressedAnimation;
		inline static constexpr auto VTABLE = VTABLE_hkaSplineCompressedAnimation;

		hkaSplineCompressedAnimation(const hkaSplineCompressedAnimation&) = delete;
		hkaSplineCompressedAnimation& operator=(const hkaSplineCompressedAnimation&) = delete;

		std::int32_t                 numFrames;          // 38 - SE 0xB70B40
		std::int32_t                 numBlocks;          // 3C
		std::int32_t                 maxFramesPerBlock;  // 40
		std::byte                    unk44[0x14];
		const hkArray<std::uint32_t> blockOffsets;  // 58 - SE 0xB70470
		std::byte                    unk68[0x30];
		const hkArray<std::uint8_t>  data;  // 98 - SE 0xB70483, 0xB70B60 and 0xB70BF0
		std::byte                    unkA8[8];
	};
	static_assert(offsetof(hkaSplineCompressedAnimation, numFrames) == 0x38);
	static_assert(offsetof(hkaSplineCompressedAnimation, blockOffsets) == 0x58);
	static_assert(offsetof(hkaSplineCompressedAnimation, data) == 0x98);
	static_assert(sizeof(hkaSplineCompressedAnimation) == 0xB0);  // SE 0xB1CC4E
}
#endif
