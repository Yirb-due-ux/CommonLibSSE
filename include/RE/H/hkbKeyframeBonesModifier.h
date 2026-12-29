#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkArray.h"
#	include "RE/H/hkQuaternion.h"
#	include "RE/H/hkVector4.h"
#	include "RE/H/hkbModifier.h"

// Target transforms and bone selection for keyframing.
namespace RE
{
	class hkbBoneIndexArray;

	// SE 1.5.97 C60F0 registers members at 16FF580.
	struct hkbKeyframeBonesModifierKeyframeInfo
	{
		hkVector4    keyframedPosition;  // 00
		hkQuaternion keyframedRotation;  // 10
		std::int16_t boneIndex;          // 20
		bool         isValid;            // 22
		std::uint8_t pad23[13];          // 23
	};
	static_assert(offsetof(hkbKeyframeBonesModifierKeyframeInfo, keyframedPosition) == 0x00);
	static_assert(offsetof(hkbKeyframeBonesModifierKeyframeInfo, keyframedRotation) == 0x10);
	static_assert(offsetof(hkbKeyframeBonesModifierKeyframeInfo, boneIndex) == 0x20);
	static_assert(offsetof(hkbKeyframeBonesModifierKeyframeInfo, isValid) == 0x22);
	static_assert(alignof(hkbKeyframeBonesModifierKeyframeInfo) == 0x10);
	static_assert(sizeof(hkbKeyframeBonesModifierKeyframeInfo) == 0x30);

	// SE 1.5.97 C6080 registers members at 1700E10.
	class hkbKeyframeBonesModifier : public hkbModifier
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbKeyframeBonesModifier;
		inline static constexpr auto VTABLE = VTABLE_hkbKeyframeBonesModifier;

		hkbKeyframeBonesModifier(const hkbKeyframeBonesModifier&) = delete;
		hkbKeyframeBonesModifier& operator=(const hkbKeyframeBonesModifier&) = delete;
		~hkbKeyframeBonesModifier() override;  // 00

		hkArray<hkbKeyframeBonesModifierKeyframeInfo> keyframeInfo;        // 50
		hkbBoneIndexArray*                            keyframedBonesList;  // 60
	};
	static_assert(offsetof(hkbKeyframeBonesModifier, keyframeInfo) == 0x50);
	static_assert(offsetof(hkbKeyframeBonesModifier, keyframedBonesList) == 0x60);
	static_assert(sizeof(hkbKeyframeBonesModifier) == 0x68);
}
#endif
