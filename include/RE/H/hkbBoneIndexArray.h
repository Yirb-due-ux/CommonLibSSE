#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkArray.h"
#	include "RE/H/hkbBindable.h"

// Bindable list of signed skeleton indices.
namespace RE
{
	// SE 1.5.97 C23F0 registers members at 16FB938.
	class hkbBoneIndexArray : public hkbBindable
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbBoneIndexArray;
		inline static constexpr auto VTABLE = VTABLE_hkbBoneIndexArray;

		hkbBoneIndexArray(const hkbBoneIndexArray&) = delete;
		hkbBoneIndexArray& operator=(const hkbBoneIndexArray&) = delete;
		~hkbBoneIndexArray() override;  // 00

		hkArray<std::int16_t> boneIndices;  // 30
	};
	static_assert(offsetof(hkbBoneIndexArray, boneIndices) == 0x30);
	static_assert(sizeof(hkbBoneIndexArray) == 0x40);
}
#endif
