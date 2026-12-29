#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkVector4.h"
#	include "RE/H/hkbModifier.h"

// Ground alignment parameters and progress for getting up.
namespace RE
{
	// SE 1.5.97 C5600 registers members at 1707E10.
	class hkbGetUpModifier : public hkbModifier
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbGetUpModifier;
		inline static constexpr auto VTABLE = VTABLE_hkbGetUpModifier;

		hkbGetUpModifier(const hkbGetUpModifier&) = delete;
		hkbGetUpModifier& operator=(const hkbGetUpModifier&) = delete;
		~hkbGetUpModifier() override;  // 00

		hkVector4    groundNormal;             // 50
		float        duration;                 // 60
		float        alignWithGroundDuration;  // 64
		std::int16_t rootBoneIndex;            // 68
		std::int16_t otherBoneIndex;           // 6A
		std::int16_t anotherBoneIndex;         // 6C
		std::uint8_t pad6E[2];                 // 6E
		float        timeSinceBegin;           // 70
		float        timeStep;                 // 74
		bool         initNextModify;           // 78
		std::uint8_t pad79[7];                 // 79
	};
	static_assert(offsetof(hkbGetUpModifier, groundNormal) == 0x50);
	static_assert(offsetof(hkbGetUpModifier, duration) == 0x60);
	static_assert(offsetof(hkbGetUpModifier, alignWithGroundDuration) == 0x64);
	static_assert(offsetof(hkbGetUpModifier, rootBoneIndex) == 0x68);
	static_assert(offsetof(hkbGetUpModifier, otherBoneIndex) == 0x6A);
	static_assert(offsetof(hkbGetUpModifier, anotherBoneIndex) == 0x6C);
	static_assert(offsetof(hkbGetUpModifier, timeSinceBegin) == 0x70);
	static_assert(offsetof(hkbGetUpModifier, timeStep) == 0x74);
	static_assert(offsetof(hkbGetUpModifier, initNextModify) == 0x78);
	static_assert(alignof(hkbGetUpModifier) == 0x10);
	static_assert(sizeof(hkbGetUpModifier) == 0x80);
}
#endif
