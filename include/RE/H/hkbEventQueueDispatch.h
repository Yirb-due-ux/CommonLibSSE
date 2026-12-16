#pragma once

#include "RE/H/hkMemoryRouter.h"
#include "RE/H/hkbEventQueue.h"

// Only the SE event specialization moves 24-byte elements. See A0DEC2-A0DEDF and 9EF190-9EF29D.
namespace RE::hkbEventQueueDispatch
{
	using Ring = hkQueue<hkbEvent>;
	using SetCapacity = void (*)(Ring*, std::int32_t);

	inline REL::Relocation<SetCapacity> ResolveSetCapacity()
	{
		return REL::Relocation<SetCapacity>{ REL::ID(57752) };  // hkQueue<hkbEvent>::setCapacity, SE 0x9EF190
	}

	static_assert(sizeof(hkbEvent) == 0x18);
	static_assert(sizeof(Ring) == 0x18);
	static_assert(offsetof(Ring, data) == 0x00);
	static_assert(offsetof(Ring, capacity) == 0x08);
	static_assert(offsetof(Ring, head) == 0x0C);
	static_assert(offsetof(Ring, tail) == 0x10);
	static_assert(offsetof(Ring, elementsInUse) == 0x14);
	static_assert(offsetof(hkMemoryRouter, Heap) == 0x58);
}
