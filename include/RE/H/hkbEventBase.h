#pragma once

#include "RE/H/hkRefPtr.h"
#include "RE/H/hkbEventPayload.h"

namespace RE
{
	class hkbEventPayload;

	class hkbEventBase
	{
	public:
		enum SystemEventIDs : std::uint32_t
		{
			kNull = static_cast<std::underlying_type_t<SystemEventIDs>>(-1)
		};

		// Inspect queued events by reference. SE A3CF9C borrows the payload for
		// dispatch. Only the owning event property manages that reference.
		SystemEventIDs            id;       // 00
		std::uint32_t             pad04;    // 04
		hkRefPtr<hkbEventPayload> payload;  // 08
	};
	static_assert(offsetof(hkbEventBase, id) == 0);
	static_assert(offsetof(hkbEventBase, payload) == 0x08);
	static_assert(sizeof(hkbEventBase) == 0x10);
}
