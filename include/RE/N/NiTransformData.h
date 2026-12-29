#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/N/NiFloatKey.h"
#	include "RE/N/NiObject.h"
#	include "RE/N/NiPosKey.h"
#	include "RE/N/NiRotKey.h"

// The engine owns the three key arrays and destroys them by key type in SE CDEB50.
namespace RE
{
	class NiTransformData : public NiObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_NiTransformData;
		inline static constexpr auto Ni_RTTI = NiRTTI_NiTransformData;
		inline static constexpr auto VTABLE = VTABLE_NiTransformData;

		using KeyType = NiAnimationKey::KeyType;

		NiTransformData(const NiTransformData&) = delete;
		NiTransformData& operator=(const NiTransformData&) = delete;
		~NiTransformData() override;  // 00

		const NiRTTI* GetRTTI() const override;  // 02

		// SE CD2D04, CD2D5F and CD2DB3 read position, rotation and scale in that order.
		std::uint16_t numKeysRot;    // 10
		std::uint16_t numKeysPos;    // 12
		std::uint16_t numKeysScale;  // 14
		std::uint16_t pad16;         // 16
		KeyType       typeRot;       // 18
		KeyType       typePos;       // 1C
		KeyType       typeScale;     // 20
		std::uint8_t  keySizeRot;    // 24
		std::uint8_t  keySizePos;    // 25
		std::uint8_t  keySizeScale;  // 26
		std::uint8_t  pad27;         // 27
		NiRotKey*     keysRot;       // 28
		NiPosKey*     keysPos;       // 30
		NiFloatKey*   keysScale;     // 38
	};
	static_assert(offsetof(NiTransformData, numKeysRot) == 0x10);
	static_assert(offsetof(NiTransformData, numKeysPos) == 0x12);
	static_assert(offsetof(NiTransformData, numKeysScale) == 0x14);
	static_assert(offsetof(NiTransformData, typeRot) == 0x18);
	static_assert(offsetof(NiTransformData, typePos) == 0x1C);
	static_assert(offsetof(NiTransformData, typeScale) == 0x20);
	static_assert(offsetof(NiTransformData, keySizeRot) == 0x24);
	static_assert(offsetof(NiTransformData, keySizePos) == 0x25);
	static_assert(offsetof(NiTransformData, keySizeScale) == 0x26);
	static_assert(offsetof(NiTransformData, keysRot) == 0x28);
	static_assert(offsetof(NiTransformData, keysPos) == 0x30);
	static_assert(offsetof(NiTransformData, keysScale) == 0x38);
	static_assert(sizeof(NiTransformData) == 0x40);
}
#endif
