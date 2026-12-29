#pragma once

#include "RE/A/AITimeStamp.h"
#include "RE/A/AITimer.h"
#include "RE/B/BGSWorldLocation.h"
#include "RE/B/BSAtomic.h"
#include "RE/B/BSPointerHandle.h"
#include "RE/C/CombatGroupDetectionListener.h"

namespace RE
{
	class Actor;
	class BSPathingLOSGridMap;
	class CombatSearchLocation;

	class CombatTarget
	{
	public:
		enum class Flags
		{
			kNone = 0,
			kTargetKnown = 1 << 0,
			kTargetLost = 1 << 1
		};

		// members
		ActorHandle      targetHandle;   // 00
		std::int32_t     detectLevel;    // 04
		float            stealthPoints;  // 08
		float            unk0C;          // 0C
		BGSWorldLocation lastKnownLoc;   // 10
#ifdef SKYRIM_SUPPORT_AE
		BGSWorldLocation unk28;  // 28
#else
		BGSWorldLocation lastDetectedLoc;  // 28
#endif
#ifdef SKYRIM_SUPPORT_AE
		BGSWorldLocation unk40;  // 40
#else
		BGSWorldLocation lastSeenLoc;  // 40
#endif
		BGSWorldLocation searchLoc;  // 58
		BGSWorldLocation unk70;      // 70
#ifdef SKYRIM_SUPPORT_AE
		AITimeStamp unk88;  // 88 - unk40
#else
		AITimeStamp lastSeenTimeStamp;  // 88 - lastSeenLoc
#endif
#ifdef SKYRIM_SUPPORT_AE
		AITimeStamp unk8C;  // 8C - unk28
#else
		AITimeStamp lastDetectedTimeStamp;  // 8C - lastDetectedLoc
#endif
		AITimeStamp lastKnownTimeStamp;  // 90 - lastKnownLoc
#ifdef SKYRIM_SUPPORT_AE
		AITimeStamp unk94;  // 94 - ??
#else
		AITimeStamp lostTimeStamp;  // 94
#endif
		AITimeStamp unk98;  // 98 - unk58
		AITimeStamp unk9C;  // 9C - unk70
#ifdef SKYRIM_SUPPORT_AE
		ActorHandle attackedMember;  // A0
#else
		ActorHandle detectingMember;  // A0 - cached detector, may be empty or stale after a level change
#endif
		std::uint16_t                      attackerCount;  // A4
		REX::EnumSet<Flags, std::uint16_t> flags;          // A6
	};
#ifndef SKYRIM_SUPPORT_AE
	static_assert(offsetof(CombatTarget, lastDetectedLoc) == 0x28);
	static_assert(offsetof(CombatTarget, lastSeenLoc) == 0x40);
	static_assert(offsetof(CombatTarget, lastSeenTimeStamp) == 0x88);
	static_assert(offsetof(CombatTarget, lastDetectedTimeStamp) == 0x8C);
	static_assert(offsetof(CombatTarget, lostTimeStamp) == 0x94);
	static_assert(offsetof(CombatTarget, detectingMember) == 0xA0);
	static_assert(offsetof(CombatTarget, flags) == 0xA6);
#endif
	static_assert(sizeof(CombatTarget) == 0xA8);

	class CombatMember
	{
	public:
		// members
		ActorHandle memberHandle;              // 00
		float       groupStrengthUpdateTimer;  // 04
		float       threatValue;               // 08
	};
	static_assert(sizeof(CombatMember) == 0x0C);

	struct CombatSearchDoor
	{
	public:
		// members
		ObjectRefHandle doorHandle;        // 00
		ObjectRefHandle linkedDoorHandle;  // 04
		std::uint8_t    unk08;             // 08
		std::uint8_t    unk09;             // 09
		std::uint8_t    unk0A;             // 0A
	};
	static_assert(sizeof(CombatSearchDoor) == 0xC);

	class CombatGroup
	{
	public:
#ifndef SKYRIM_SUPPORT_AE
		struct TargetDetectionData
		{
			std::int32_t level;
			AITimeStamp  lastDetected;
			bool         known;
			bool         lost;
		};

		[[nodiscard]] bool IsTarget(Actor* a_actor) const
		{
			if (!a_actor) {
				return false;
			}
			using func_t = bool (*)(const CombatGroup*, Actor*);
			static REL::Relocation<func_t> func{ REL::ID(43484) };  // CombatGroup::IsTarget(Actor*), SE 0x76A5E0
			return func(this, a_actor);
		}

		[[nodiscard]] bool IsTarget(const ActorHandle& a_handle) const
		{
			using func_t = bool (*)(const CombatGroup*, const ActorHandle&);
			static REL::Relocation<func_t> func{ REL::ID(43485) };  // CombatGroup::IsTarget(handle), SE 0x76A690
			return func(this, a_handle);
		}

		[[nodiscard]] bool CheckTargetValid(Actor* a_actor) const
		{
			using func_t = decltype(&CombatGroup::CheckTargetValid);
			static REL::Relocation<func_t> func{ REL::ID(43530) };  // CombatGroup::CheckTargetValid, SE 0x76E220
			return func(this, a_actor);
		}

		// Returns false for a missing target. The native lookup then writes -1000, -FLT_MAX and two false flags.
		[[nodiscard]] bool GetTargetDetectionData(Actor& a_target, TargetDetectionData& a_out) const
		{
			using func_t = bool (*)(const CombatGroup*, Actor*, std::int32_t&, AITimeStamp&, bool&, bool&);
			static REL::Relocation<func_t> func{ REL::ID(43503) };  // CombatGroup::GetTargetDetectionData, SE 0x76BCD0
			BSReadLockGuard                guard(lock);
			return func(this, &a_target, a_out.level, a_out.lastDetected, a_out.known, a_out.lost);
		}

		[[nodiscard]] AITimeStamp GetTargetLastDetectedTimeStamp(Actor& a_target) const
		{
			// SE writes to RDX and takes the actor in R8 even though our timestamp is a four-byte POD.
			using func_t = AITimeStamp* (*)(const CombatGroup*, AITimeStamp*, Actor*);
			static REL::Relocation<func_t> func{ REL::ID(43507) };  // CombatGroup::GetTargetLastDetectedTimeStamp, SE 0x76BF30
			AITimeStamp                    result;
			BSReadLockGuard                guard(lock);
			func(this, &result, &a_target);
			return result;
		}

		[[nodiscard]] bool IsMember(Actor* a_actor) const
		{
			if (!a_actor) {
				return false;
			}
			using func_t = bool (*)(const CombatGroup*, Actor*);
			static REL::Relocation<func_t> func{ REL::ID(43491) };  // CombatGroup::IsMember(Actor*), SE 0x76AB60
			return func(this, a_actor);
		}

		[[nodiscard]] bool IsMember(const ActorHandle& a_handle) const
		{
			using func_t = bool (*)(const CombatGroup*, const ActorHandle&);
			static REL::Relocation<func_t> func{ REL::ID(43492) };  // CombatGroup::IsMember(handle), SE 0x76AC10
			return func(this, a_handle);
		}

		[[nodiscard]] bool IsSearching() const noexcept
		{
			return searchState != 0;  // SE 0x808020
		}
#endif

		// members
		std::uint32_t                 groupID;                      // 000
		std::uint32_t                 groupIndex;                   // 004
		BSTArray<CombatTarget>        targets;                      // 008
		BSTArray<CombatMember>        members;                      // 020
		CombatGroupDetectionListener* detectionListener;            // 038
		AITimer                       allyKilledTimer;              // 040
		AITimer                       avoidThreathTimer;            // 048
		AITimer                       unk50;                        // 050
		AITimer                       detectionDialogueTimers[11];  // 058
		AITimer                       updateTimer;                  // 0B0
		AITimer                       musicThreatRatioTimer;        // 0B8
		AITimer                       unkC0;                        // 0C0
		float                         unkC8;                        // 0C8
		float                         unkCC;                        // 0CC
		float                         unkD0;                        // 0D0
		float                         unkD4;                        // 0D4
		std::uint32_t                 searchState;                  // 0D8
		std::uint32_t                 padDC;                        // 0DC
		BSPathingLOSGridMap*          gridMap;                      // 0E0
		AITimer                       searchUpdateTimer;            // 0E8
		AITimer                       searchAreaUpdateTimer;        // 0F0
		AITimeStamp                   searchStartedTimeStamp;       // 0F8
#ifdef SKYRIM_SUPPORT_AE
		ActorHandle targetToSearchFor;  // 0FC
#else
		ActorHandle searchingMember;  // 0FC
#endif
		BGSWorldLocation               searchTargetLoc;         // 100
		float                          searchRadius;            // 118
		std::uint32_t                  pad11C;                  // 11C
		BSTArray<CombatSearchLocation> searchLocations;         // 120
		BSTArray<CombatSearchDoor>     searchDoors;             // 138
		std::uint32_t                  initializedMemberCount;  // 150 - count
		std::uint32_t                  fleeCount;               // 154
		std::uint32_t                  fightCount;              // 158
		std::uint8_t                   musicState;              // 15C
		std::uint8_t                   unk15D;                  // 15D
		std::uint8_t                   unk15E;                  // 15E
		std::uint8_t                   unk15F;                  // 15F
		mutable BSReadWriteLock        lock;                    // 160
	};
#ifndef SKYRIM_SUPPORT_AE
	static_assert(offsetof(CombatGroup, targets) == 0x08);
	static_assert(offsetof(CombatGroup, members) == 0x20);
	static_assert(offsetof(CombatGroup, searchingMember) == 0xFC);
	static_assert(offsetof(CombatGroup, searchState) == 0xD8);
	static_assert(offsetof(CombatGroup, lock) == 0x160);
#endif
	static_assert(sizeof(CombatGroup) == 0x168);
}
