#pragma once

#include "RE/B/BShkbAnimationGraph.h"
#include "RE/B/bhkCharacterController.h"
#include "RE/B/bhkWorld.h"
#include "RE/H/hkpWorldRayCastInput.h"
#include "RE/H/hkpWorldRayCastOutput.h"

// SE 1.5.97 uses the graph world for pose delivery and its C598 lock for DA7820 ray casts.
namespace RE::bhkWorldQuery
{
	using TryLockForRead = bool (*)(BSReadWriteLock*);

	inline REL::Relocation<TryLockForRead> ResolveTryLockForRead()
	{
		// Same reader-count operation as C072D0, with an immediate false return on writer contention.
		return REL::Relocation<TryLockForRead>{ REL::ID(66980) };  // BSReadWriteLock::TryLockForRead, SE 0xC074D0
	}

	static_assert(offsetof(BShkbAnimationGraph, holder) == 0x210);
	static_assert(offsetof(BShkbAnimationGraph, physicsWorld) == 0x238);
	static_assert(offsetof(bhkWorld, worldLock) == 0xC598);
	static_assert(offsetof(bhkCharacterController, flags) == 0x218);
	static_assert(offsetof(bhkCharacterController, surfaceInfo) == 0x1A0);
	static_assert(offsetof(hkpSurfaceInfo, surfaceNormal) == 0x10);
	static_assert(offsetof(bhkCharacterController, supportNorm) == 0x110);
	static_assert(offsetof(hkpWorldRayCastInput, filterInfo) == 0x24);
	static_assert(offsetof(hkpWorldRayCastOutput, rootCollidable) == 0x50);
	static_assert(sizeof(BSReadWriteLock) == 8);
	static_assert(sizeof(hkpWorldRayCastInput) == 0x30);
	static_assert(sizeof(hkpWorldRayCastOutput) == 0x60);
}
