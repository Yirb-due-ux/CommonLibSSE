#pragma once

#include "RE/N/NiPoint3.h"

namespace RE
{
	// Borrowed input prefix; only the engine allocates the complete movement input.
	struct bhkCharacterControllerMovement
	{
		bhkCharacterControllerMovement() = delete;
		bhkCharacterControllerMovement(const bhkCharacterControllerMovement&) = delete;
		bhkCharacterControllerMovement& operator=(const bhkCharacterControllerMovement&) = delete;

		float deltaTime;  // 00
#ifdef SKYRIM_SUPPORT_AE
		float    unk04;        // 04
		float    unk08;        // 08
		float    unk0C;        // 0C
		NiPoint3 translation;  // 10
#else
		NiPoint3 rotation;       // 04 - actor Euler angles, updated by the controller
		NiPoint3 translation;    // 10
		float    movementSpeed;  // 1C - before the controller normalizes it
		bool     unk20;          // 20
#endif
	};
	static_assert(offsetof(bhkCharacterControllerMovement, translation) == 0x10);
#ifndef SKYRIM_SUPPORT_AE
	static_assert(offsetof(bhkCharacterControllerMovement, rotation) == 0x04);
	static_assert(offsetof(bhkCharacterControllerMovement, movementSpeed) == 0x1C);
	static_assert(offsetof(bhkCharacterControllerMovement, unk20) == 0x20);
#endif
}
