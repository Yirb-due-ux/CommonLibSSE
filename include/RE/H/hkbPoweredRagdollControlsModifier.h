#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkbModifier.h"
#	include "RE/H/hkbPoweredRagdollControlData.h"
#	include "RE/H/hkbWorldFromModelModeData.h"

// Powered constraints and the bones affected by this modifier.
namespace RE
{
	class hkbBoneIndexArray;
	class hkbBoneWeightArray;

	// SE 1.5.97 C72E0 registers members at 1704260.
	class hkbPoweredRagdollControlsModifier : public hkbModifier
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbPoweredRagdollControlsModifier;
		inline static constexpr auto VTABLE = VTABLE_hkbPoweredRagdollControlsModifier;

		hkbPoweredRagdollControlsModifier(const hkbPoweredRagdollControlsModifier&) = delete;
		hkbPoweredRagdollControlsModifier& operator=(const hkbPoweredRagdollControlsModifier&) = delete;
		~hkbPoweredRagdollControlsModifier() override;  // 00

		hkbPoweredRagdollControlData controlData;             // 50
		hkbBoneIndexArray*           bones;                   // 70
		hkbWorldFromModelModeData    worldFromModelModeData;  // 78
		hkbBoneWeightArray*          boneWeights;             // 80
		std::uint8_t                 pad88[8];                // 88
	};
	static_assert(offsetof(hkbPoweredRagdollControlsModifier, controlData) == 0x50);
	static_assert(offsetof(hkbPoweredRagdollControlsModifier, bones) == 0x70);
	static_assert(offsetof(hkbPoweredRagdollControlsModifier, worldFromModelModeData) == 0x78);
	static_assert(offsetof(hkbPoweredRagdollControlsModifier, boneWeights) == 0x80);
	static_assert(sizeof(hkbPoweredRagdollControlsModifier) == 0x90);
}
#endif
