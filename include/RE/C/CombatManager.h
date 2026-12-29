#pragma once

#include "RE/A/AITimeStamp.h"
#include "RE/A/AITimer.h"
#include "RE/B/BSAtomic.h"
#include "RE/B/BSPointerHandle.h"
#include "RE/B/BSTArray.h"
#include "RE/B/BSTHashMap.h"
#include "RE/C/CombatThreat.h"
#include "RE/N/NiSmartPointer.h"
#include "RE/N/NiTArray.h"

namespace RE
{
	class Actor;
	class CombatCoverMap;
	class CombatGroup;
	class CombatTargetMap;
	class CombatThreat;

	struct CombatThreatMap
	{
#ifndef SKYRIM_SUPPORT_AE
		// Use on the combat update thread while the manager and its collision tables are live.
		// Results own the threats, but the array's scratch storage belongs to the calling thread.
		using Results = BSScrapArray<NiPointer<CombatThreat>>;

		[[nodiscard]] NiPointer<CombatThreat> GetThreat(FormID a_id) const;

		// Each query replaces the output and returns estimated damage / current health.
		// With zero health the native ratio can be non-finite. Only the anticipated query filters by view angle.
		[[nodiscard]] float FindAnticipatedThreats(Actor& a_actor, float a_seconds, Results& a_out) const;
		[[nodiscard]] float FindThreatsAtPosition(Actor& a_actor, NiPoint3 a_position, float a_seconds, Results& a_out) const;
		[[nodiscard]] float FindThreatsAlongDisplacement(Actor& a_actor, NiPoint3 a_displacement, float a_seconds, Results& a_out) const;
#endif

		BSTHashMap<std::uint32_t, NiPointer<CombatThreat>> threats;                   // 00
		mutable BSReadWriteLock                            lock;                      // 30
		AITimeStamp                                        lastThreatAddedTimeStamp;  // 38
	};
#ifndef SKYRIM_SUPPORT_AE
	static_assert(sizeof(CombatThreatMap::Results) == 0x20);
	static_assert(offsetof(CombatThreatMap, lock) == 0x30);
	static_assert(offsetof(CombatThreatMap, lastThreatAddedTimeStamp) == 0x38);
#endif
	static_assert(sizeof(CombatThreatMap) == 0x40);

	class CombatManager
	{
	public:
		[[nodiscard]] static CombatManager* GetSingleton()
		{
			static REL::Relocation<CombatManager**> singleton{ RELOCATION_ID(518706, 405246) };
			return *singleton;
		}

		// members
		NiTPrimitiveArray<CombatGroup*>         combatGroups;            // 00
		mutable BSReadWriteLock                 lock;                    // 18
		BSTHashMap<ActorHandle, std::uint64_t>* localActorTargetingMap;  // 20
		CombatThreatMap*                        combatThreatMap;         // 28 - reacquire after a manager reset
#ifdef SKYRIM_SUPPORT_AE
		std::uint64_t unk30;  // 30
		std::uint64_t unk38;  // 38
#else
		CombatCoverMap*  combatCoverMap;   // 30
		CombatTargetMap* combatTargetMap;  // 38
#endif
		std::uint64_t unk40;                  // 40
		AITimeStamp   musicStartedTimeStamp;  // 48
		AITimer       musicStopTimer;         // 4C
		AITimer       musicUpdateTimer;       // 54
		std::uint32_t combatCount;            // 5C
		std::uint32_t groupCount;             // 60
		std::uint32_t unk64;                  // 64
	};
#ifndef SKYRIM_SUPPORT_AE
	static_assert(offsetof(CombatManager, combatThreatMap) == 0x28);
	static_assert(offsetof(CombatManager, combatCoverMap) == 0x30);
	static_assert(offsetof(CombatManager, combatTargetMap) == 0x38);
#endif
	static_assert(sizeof(CombatManager) == 0x68);
}
