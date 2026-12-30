#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include <cstdint>

namespace RE
{
	class hkVector4;

	class hkaRaycastInterface
	{
	public:
		virtual ~hkaRaycastInterface() = default;  // 00

		// A null filter uses slot 02. Slot 01 may ignore the filter, as CachedRaycastData does on SE.
		[[nodiscard]] static bool CastRayWithOptionalFilter(hkaRaycastInterface& a_receiver, const hkVector4& a_from, const hkVector4& a_to, const std::uint32_t* a_filter, float& a_fraction, hkVector4& a_normal);

		[[nodiscard]] bool CastRay(const hkVector4& a_from, const hkVector4& a_to, std::uint32_t a_filter, float& a_fraction, hkVector4& a_normal)
		{
			std::uint8_t result{};
			CastRayFilteredImpl(&result, a_from, a_to, a_filter, a_fraction, a_normal);
			return result != 0;
		}

		[[nodiscard]] bool CastRay(const hkVector4& a_from, const hkVector4& a_to, float& a_fraction, hkVector4& a_normal)
		{
			std::uint8_t result{};
			CastRayImpl(&result, a_from, a_to, a_fraction, a_normal);
			return result != 0;
		}

	private:
		// The SE x64 receiver returns hkBool through caller storage in RDX.
		virtual std::uint8_t* CastRayFilteredImpl(std::uint8_t* a_result, const hkVector4& a_from, const hkVector4& a_to, std::uint32_t a_filter, float& a_fraction, hkVector4& a_normal) = 0;  // 01
		virtual std::uint8_t* CastRayImpl(std::uint8_t* a_result, const hkVector4& a_from, const hkVector4& a_to, float& a_fraction, hkVector4& a_normal) = 0;                                  // 02
	};
	static_assert(sizeof(hkaRaycastInterface) == 0x8);
}
#endif
