#include "RE/C/CombatManager.h"

#ifndef SKYRIM_SUPPORT_AE
namespace RE
{
	// Keep native shape tags private. SE uses them as indices into the combat collision table.
	namespace
	{
		struct MovingCapsule
		{
			std::uint32_t type;
			std::byte     capsule[0x24];
			NiPoint3      displacement;
		};
		static_assert(offsetof(MovingCapsule, displacement) == 0x28);
		static_assert(sizeof(MovingCapsule) == 0x34);
	}

	NiPointer<CombatThreat> CombatThreatMap::GetThreat(FormID a_id) const
	{
		using func_t = CombatThreat* (*)(const CombatThreatMap*, FormID);
		static REL::Relocation<func_t> func{ REL::ID(45967) };  // CombatThreatMap::GetThreat, SE 0x7B8290
		// The native lookup releases its temporary reference before returning.
		BSReadLockGuard guard(lock);
		return NiPointer<CombatThreat>{ func(this, a_id) };
	}

	float CombatThreatMap::FindAnticipatedThreats(Actor& a_actor, float a_seconds, Results& a_out) const
	{
		using func_t = float (*)(const CombatThreatMap*, Actor*, float, Results&);
		static REL::Relocation<func_t> func{ REL::ID(45968) };  // CombatThreatMap::FindAnticipatedThreats, SE 0x7B8350
		// Unlike the shape query, this iterator has no internal read lock.
		BSReadLockGuard guard(lock);
		return func(this, &a_actor, a_seconds, a_out);
	}

	float CombatThreatMap::FindThreatsAtPosition(Actor& a_actor, NiPoint3 a_position, float a_seconds, Results& a_out) const
	{
		// Copy the position before native code releases the previous results. It may refer to one of them.
		using func_t = float (*)(const CombatThreatMap*, Actor*, const NiPoint3&, float, Results&);
		static REL::Relocation<func_t> func{ REL::ID(45969) };  // CombatThreatMap::FindThreats at a point, SE 0x7B8590
		return func(this, &a_actor, a_position, a_seconds, a_out);
	}

	float CombatThreatMap::FindThreatsAlongDisplacement(Actor& a_actor, NiPoint3 a_displacement, float a_seconds, Results& a_out) const
	{
		using build_t = void (*)(Actor*, const NiPoint3&, MovingCapsule&);
		static REL::Relocation<build_t> build{ REL::ID(32573) };  // Build moving actor capsule, SE 0x503360
		using query_t = float (*)(const CombatThreatMap*, Actor*, const MovingCapsule&, float, Results&);
		static REL::Relocation<query_t> query{ REL::ID(45970) };  // CombatThreatMap::FindThreats with a shape, SE 0x7B86C0

		// The builder starts at the actor's current position. Its second argument is already a displacement.
		MovingCapsule shape{};
		build(&a_actor, a_displacement, shape);
		return query(this, &a_actor, shape, a_seconds, a_out);
	}
}
#endif
