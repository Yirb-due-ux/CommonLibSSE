#pragma once

#include "RE/H/hkbRigidBodySetup.h"

namespace RE
{
#ifndef SKYRIM_SUPPORT_AE
	class hkpCharacterControllerCinfo;

	// SE C2960 registers four direct members at 17064E0 for the embedded
	// hkbCharacterDataCharacterControllerInfo record.
	struct hkbCharacterControllerSetup
	{
		float                        capsuleHeight;        // 00
		float                        capsuleRadius;        // 04
		std::uint32_t                collisionFilterInfo;  // 08
		std::uint32_t                pad0C;                // 0C
		hkpCharacterControllerCinfo* controllerCInfo;      // 10
	};
	static_assert(offsetof(hkbCharacterControllerSetup, capsuleHeight) == 0x00);
	static_assert(offsetof(hkbCharacterControllerSetup, capsuleRadius) == 0x04);
	static_assert(offsetof(hkbCharacterControllerSetup, collisionFilterInfo) == 0x08);
	static_assert(offsetof(hkbCharacterControllerSetup, controllerCInfo) == 0x10);
	static_assert(sizeof(hkbCharacterControllerSetup) == 0x18);
#else
	class hkReferencedObject;

	struct hkbCharacterControllerSetup
	{
		// members
		hkbRigidBodySetup   rigidBodySetup;   // 00
		hkReferencedObject* controllerCInfo;  // 20
	};
	static_assert(sizeof(hkbCharacterControllerSetup) == 0x28);
#endif
}
