#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/B/BSPointerHandle.h"
#	include "RE/H/hkaRaycastInterface.h"
#	include "RE/Offsets_RTTI.h"
#	include "RE/Offsets_VTABLE.h"

#	include <cstddef>

namespace RE
{
	class bhkWorld;
	class hkpCachingShapePhantom;

	// Borrowed pool entry returned by BGSFootIkRaycastInterfaceDB in Skyrim SE 1.5.97.
	class CachedRaycastData : public hkaRaycastInterface
	{
	public:
		inline static constexpr auto    RTTI = RTTI_CachedRaycastData;
		inline static constexpr auto    VTABLE = VTABLE_CachedRaycastData;
		inline static constexpr REL::ID FilteredCastRayID{ 31991 };  // 01 - Filtered CastRay, SE 0x4E8A00
		inline static constexpr REL::ID CastRayID{ 31990 };          // 02 - CastRay, SE 0x4E8710

		ObjectRefHandle         reference;  // 08
		std::byte               unk0C[0x04];
		hkpCachingShapePhantom* shapePhantom;  // 10
		std::byte               unk18[0x08];
		bhkWorld*               world;        // 20
		std::uint32_t           systemGroup;  // 28 - Copied to the high 16 bits of the pick filter.
		std::byte               unk2C[0x0C];

	private:
		CachedRaycastData() = delete;
		CachedRaycastData(const CachedRaycastData&) = delete;
		CachedRaycastData& operator=(const CachedRaycastData&) = delete;

		~CachedRaycastData() override;
		std::uint8_t* CastRayFilteredImpl(std::uint8_t* a_result, const hkVector4& a_from, const hkVector4& a_to, std::uint32_t a_filter, float& a_fraction, hkVector4& a_normal) override;
		std::uint8_t* CastRayImpl(std::uint8_t* a_result, const hkVector4& a_from, const hkVector4& a_to, float& a_fraction, hkVector4& a_normal) override;
	};
	static_assert(offsetof(CachedRaycastData, reference) == 0x08);
	static_assert(offsetof(CachedRaycastData, shapePhantom) == 0x10);
	static_assert(offsetof(CachedRaycastData, world) == 0x20);
	static_assert(offsetof(CachedRaycastData, systemGroup) == 0x28);
	static_assert(sizeof(CachedRaycastData) == 0x38);
}
#endif
