#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkReferencedObject.h"
#	include "RE/H/hkaSkeletonMapperData.h"

// Runtime mapping object associated with a skeleton pair.
namespace RE
{
	// SE 1.5.97 D41C0 registers members at 1744658.
	class hkaSkeletonMapper : public hkReferencedObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkaSkeletonMapper;
		inline static constexpr auto VTABLE = VTABLE_hkaSkeletonMapper;

		hkaSkeletonMapper(const hkaSkeletonMapper&) = delete;
		hkaSkeletonMapper& operator=(const hkaSkeletonMapper&) = delete;
		~hkaSkeletonMapper() override;  // 00

		hkaSkeletonMapperData mapping;  // 10
	};
	static_assert(offsetof(hkaSkeletonMapper, mapping) == 0x10);
	static_assert(sizeof(hkaSkeletonMapper) == 0x90);
}
#endif
