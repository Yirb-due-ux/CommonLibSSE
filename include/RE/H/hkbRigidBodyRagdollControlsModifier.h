#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkbModifier.h"
#	include "RE/H/hkbRigidBodyRagdollControlData.h"

// Keyframed rigid body controls and their bone selection.
namespace RE
{
	class hkbBoneIndexArray;

	// SE 1.5.97 C7AD0 registers members at 16FE850.
	class hkbRigidBodyRagdollControlsModifier : public hkbModifier
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbRigidBodyRagdollControlsModifier;
		inline static constexpr auto VTABLE = VTABLE_hkbRigidBodyRagdollControlsModifier;

		hkbRigidBodyRagdollControlsModifier(const hkbRigidBodyRagdollControlsModifier&) = delete;
		hkbRigidBodyRagdollControlsModifier& operator=(const hkbRigidBodyRagdollControlsModifier&) = delete;
		~hkbRigidBodyRagdollControlsModifier() override;  // 00

		hkbRigidBodyRagdollControlData controlData;  // 50
		hkbBoneIndexArray*             bones;        // 90
		std::uint8_t                   pad98[8];     // 98
	};
	static_assert(offsetof(hkbRigidBodyRagdollControlsModifier, controlData) == 0x50);
	static_assert(offsetof(hkbRigidBodyRagdollControlsModifier, bones) == 0x90);
	static_assert(sizeof(hkbRigidBodyRagdollControlsModifier) == 0xA0);
}
#endif
