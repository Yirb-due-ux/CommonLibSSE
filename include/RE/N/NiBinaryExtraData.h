#pragma once

#ifndef SKYRIM_SUPPORT_AE

#	include "RE/N/NiExtraData.h"
#	include <span>

namespace RE
{
	class NiBinaryExtraData : public NiExtraData
	{
	public:
		NiBinaryExtraData() = delete;
		NiBinaryExtraData(const NiBinaryExtraData&) = delete;
		NiBinaryExtraData&           operator=(const NiBinaryExtraData&) = delete;
		inline static constexpr auto RTTI = RTTI_NiBinaryExtraData;
		inline static constexpr auto Ni_RTTI = NiRTTI_NiBinaryExtraData;
		inline static constexpr auto VTABLE = VTABLE_NiBinaryExtraData;

		// The span borrows its bytes from this object.
		[[nodiscard]] std::span<const std::uint8_t> GetBytes() const noexcept
		{
			return data ? std::span<const std::uint8_t>(data, size) : std::span<const std::uint8_t>();
		}

		// SE 1.5.97 LoadBinary/SaveBinary 140C83C80/140C83D50; equality and sized destruction 140C83DF0/140C83F00.
		const std::uint8_t* data;   // 18
		std::uint32_t       size;   // 20
		std::uint32_t       pad24;  // 24
	};
	static_assert(offsetof(NiBinaryExtraData, data) == 0x18);
	static_assert(offsetof(NiBinaryExtraData, size) == 0x20);
	static_assert(sizeof(NiBinaryExtraData) == 0x28);
}
#endif
