#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkArray.h"
#	include "RE/H/hkReferencedObject.h"

// Borrow the active control's bone and track maps for the lifetime of the binding.
namespace RE
{
	class hkaSkeletonMapper;

	class hkaDefaultAnimationControlMapperData : public hkReferencedObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkaDefaultAnimationControlMapperData;
		inline static constexpr auto VTABLE = VTABLE_hkaDefaultAnimationControlMapperData;

		hkaDefaultAnimationControlMapperData(const hkaDefaultAnimationControlMapperData&) = delete;
		hkaDefaultAnimationControlMapperData& operator=(const hkaDefaultAnimationControlMapperData&) = delete;
		~hkaDefaultAnimationControlMapperData() override;  // 00

		// SE B17930 retains the mapper. B0F210 initializes unmapped indices to -1.
		hkaSkeletonMapper*    mapper;                 // 10
		hkArray<std::int16_t> srcBoneToTrackIndices;  // 18
		hkArray<std::int16_t> dstBoneToTrackIndices;  // 28
		hkArray<std::int16_t> dstTrackToBoneIndices;  // 38
	};
	static_assert(offsetof(hkaDefaultAnimationControlMapperData, mapper) == 0x10);
	static_assert(offsetof(hkaDefaultAnimationControlMapperData, srcBoneToTrackIndices) == 0x18);
	static_assert(offsetof(hkaDefaultAnimationControlMapperData, dstBoneToTrackIndices) == 0x28);
	static_assert(offsetof(hkaDefaultAnimationControlMapperData, dstTrackToBoneIndices) == 0x38);
	static_assert(sizeof(hkaDefaultAnimationControlMapperData) == 0x48);
}
#endif
