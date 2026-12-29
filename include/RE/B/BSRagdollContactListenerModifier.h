#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkArray.h"
#	include "RE/H/hkbEventProperty.h"
#	include "RE/H/hkbModifier.h"
#	include "RE/H/hkpContactListener.h"

// Contact events from the selected ragdoll bones.
namespace RE
{
	class hkbBoneIndexArray;
	class hkpRigidBody;

	// SE 1.5.97 D2420 registers members at 17384E0.
	class BSRagdollContactListenerModifier : public hkbModifier, public hkpContactListener
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSRagdollContactListenerModifier;
		inline static constexpr auto VTABLE = VTABLE_BSRagdollContactListenerModifier;

		BSRagdollContactListenerModifier(const BSRagdollContactListenerModifier&) = delete;
		BSRagdollContactListenerModifier& operator=(const BSRagdollContactListenerModifier&) = delete;
		~BSRagdollContactListenerModifier() override;  // 00

		hkbEventProperty       contactEvent;        // 58
		hkbBoneIndexArray*     bones;               // 68
		bool                   throwEvent;          // 70
		std::uint8_t           pad71[7];            // 71
		hkArray<hkpRigidBody*> ragdollRigidBodies;  // 78
	};
	static_assert(offsetof(BSRagdollContactListenerModifier, contactEvent) == 0x58);
	static_assert(offsetof(BSRagdollContactListenerModifier, bones) == 0x68);
	static_assert(offsetof(BSRagdollContactListenerModifier, throwEvent) == 0x70);
	static_assert(offsetof(BSRagdollContactListenerModifier, ragdollRigidBodies) == 0x78);
	static_assert(sizeof(BSRagdollContactListenerModifier) == 0x88);
}
#endif
