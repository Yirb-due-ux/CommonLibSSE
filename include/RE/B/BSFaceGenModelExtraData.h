#pragma once

#ifndef SKYRIM_SUPPORT_AE

#	include "RE/N/NiExtraData.h"

namespace RE
{
	class BSFaceGenModel;

	class BSFaceGenModelExtraData : public NiExtraData
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSFaceGenModelExtraData;
		inline static constexpr auto Ni_RTTI = NiRTTI_BSFaceGenModelExtraData;
		inline static constexpr auto VTABLE = VTABLE_BSFaceGenModelExtraData;
		BSFaceGenModelExtraData() = delete;
		BSFaceGenModelExtraData(const BSFaceGenModelExtraData&) = delete;
		BSFaceGenModelExtraData& operator=(const BSFaceGenModelExtraData&) = delete;

		// The name is borrowed from this object.
		[[nodiscard]] const BSFixedString* GetBoneName(std::size_t a_slot) const noexcept
		{
			return a_slot < std::size(bones) ? &bones[a_slot] : nullptr;
		}

		// SE 1.5.97: SKSE64 2.0.20 NiExtraData.h; the engine's sized destructor also frees 0x60 bytes.
		BSFaceGenModel* const model;     // 18 - Borrow only. The owner releases this reference.
		BSFixedString         bones[8];  // 20
	};
	static_assert(offsetof(BSFaceGenModelExtraData, model) == 0x18);
	static_assert(offsetof(BSFaceGenModelExtraData, bones) == 0x20);
	static_assert(sizeof(BSFaceGenModelExtraData) == 0x60);
}
#endif
