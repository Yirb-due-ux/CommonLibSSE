#pragma once

#include "RE/A/ActorLOSLocation.h"

#include "RE/A/AITimeStamp.h"
#include "RE/A/AITimer.h"
#include "RE/B/BGSWorldLocation.h"
#include "RE/B/BSTArray.h"
#include "RE/C/CombatThreat.h"
#include "RE/N/NiPoint3.h"
#include "RE/N/NiSmartPointer.h"

namespace RE
{
	class CombatController;
	class CombatThreat;

	struct UnreachableLocation
	{
	public:
		// members
		BGSWorldLocation loc;        // 00
		AITimeStamp      timestamp;  // 18
		std::uint32_t    pad20;      // 20
	};
	static_assert(sizeof(UnreachableLocation) == 0x20);

	class CombatState
	{
	public:
		// members
		float unk00;       // 00
		bool  isFleeing;   // 04
		bool  isDetected;  // 05
#ifdef SKYRIM_SUPPORT_AE
		std::uint8_t unk06;  // 06
		std::uint8_t unk07;  // 07
#else
		bool targetLost;   // 06 - cached for the current target
		bool targetKnown;  // 07
#endif
		std::uint8_t unk08;  // 08
#ifdef SKYRIM_SUPPORT_AE
		std::uint8_t unk09;  // 09
#else
		std::uint8_t hasTargetLOS;  // 09 - can be synthesized at lower process levels
#endif
		std::uint8_t unk0A;  // 0A
		std::uint8_t unk0B;  // 0B
#ifdef SKYRIM_SUPPORT_AE
		std::uint32_t unk0C;  // 0C
		NiPoint3      unk10;  // 10
#else
		ACTOR_LOS_LOCATION targetLOSLocation;  // 0C
		NiPoint3           lastSeenPosition;   // 10
#endif
		AITimeStamp activeCombatantLastSeenTime;  // 1C
#ifdef SKYRIM_SUPPORT_AE
		AITimeStamp unk20;  // 20
#else
		AITimeStamp targetLastDetectedTime;  // 20
#endif
		AITimeStamp lastAttackTimeStamp;    // 24
		AITimeStamp unk28;                  // 28
		AITimer     attackDialogueTimer;    // 2C
		AITimer     tauntDialogueTimer;     // 34
		AITimer     bleedOutDialogueTimer;  // 3C
		AITimer     fleeDialogueTimer;      // 44
#ifdef SKYRIM_SUPPORT_AE
		std::uint32_t unk4C;  // 4C
#else
		float anticipatedThreatRatio;  // 4C - estimated damage / current health after the first threat update
#endif
		BSTArray<NiPointer<CombatThreat>> combatThreats;  // 50
#ifdef SKYRIM_SUPPORT_AE
		AITimeStamp unk68;  // 68
#else
		AITimeStamp lastNewThreatTime;  // 68 - removing or reordering entries does not refresh this
#endif
		std::uint8_t                  unk6C;                 // 6C
		std::uint8_t                  unk6D;                 // 6D
		float                         confidenceModifier;    // 70
		float                         threatValue;           // 74
		float                         unk78;                 // 78
		std::uint32_t                 unk7C;                 // 7C
		BSTArray<UnreachableLocation> unreachableLocations;  // 80
#ifdef SKYRIM_SUPPORT_AE
		CombatController* unk98;  // 98
#else
		CombatController* controller;  // 98 - borrowed
#endif
		std::uint8_t unkA0;                   // A0
		AITimer      strengthUpdateTimer;     // A4
		AITimer      threatRatioUpdateTimer;  // AC
		AITimer      threatUpdateTimer;       // B4
	};
#ifndef SKYRIM_SUPPORT_AE
	static_assert(offsetof(CombatState, targetLost) == 0x06);
	static_assert(offsetof(CombatState, targetKnown) == 0x07);
	static_assert(offsetof(CombatState, hasTargetLOS) == 0x09);
	static_assert(offsetof(CombatState, targetLOSLocation) == 0x0C);
	static_assert(offsetof(CombatState, lastSeenPosition) == 0x10);
	static_assert(offsetof(CombatState, activeCombatantLastSeenTime) == 0x1C);
	static_assert(offsetof(CombatState, targetLastDetectedTime) == 0x20);
	static_assert(offsetof(CombatState, anticipatedThreatRatio) == 0x4C);
	static_assert(offsetof(CombatState, combatThreats) == 0x50);
	static_assert(offsetof(CombatState, lastNewThreatTime) == 0x68);
	static_assert(offsetof(CombatState, controller) == 0x98);
#endif
	static_assert(sizeof(CombatState) == 0xC0);
}
