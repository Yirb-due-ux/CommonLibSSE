#pragma once

#include "RE/A/ActorLOSLocation.h"
#ifndef SKYRIM_SUPPORT_AE
#	include "RE/M/Movement.h"

#	include <iterator>
#	include <optional>
#endif
#include "RE/N/NiPoint3.h"

namespace RE
{
	class Actor;
	class TESObjectREFR;

	struct CombatUtilities
	{
#ifndef SKYRIM_SUPPORT_AE
		// Sprint requests share the Run speed setting. Sprint activation is handled separately.
		enum class PathGait : std::uint32_t
		{
			kWalk,
			kFastWalk,
			kJog,
			kRun
		};

		// Use a live actor during combat updates. Invalid indices never reach the native tables.
		// The engine falls back to forward for unavailable strafing and to 100 if it cannot read limits.
		[[nodiscard]] static std::optional<float> GetPathSpeed(Actor& a_actor, PathGait a_gait, Movement::SPEED_DIRECTION a_direction)
		{
			// Movement orders left, right, forward, back. Combat orders forward, back, left, right.
			static constexpr std::uint32_t directions[]{ 2, 3, 0, 1 };
			if (a_gait > PathGait::kRun || a_direction >= std::size(directions)) {
				return std::nullopt;
			}

			using func_t = float(Actor&, PathGait, std::uint32_t);
			static REL::Relocation<func_t> func{ REL::ID(49024) };  // CombatUtilities::GetPathSpeed, SE 0x82D290
			return func(a_actor, a_gait, directions[a_direction]);
		}
#endif

		static RE::NiPoint3 GetAngleToProjectedTarget(RE::NiPoint3 a_origin, RE::TESObjectREFR* a_target, float a_speed, float a_gravity, RE::ACTOR_LOS_LOCATION a_location)
		{
			using func_t = decltype(&GetAngleToProjectedTarget);
			static REL::Relocation<func_t> func{ RELOCATION_ID(46022, 47286) };
			return func(a_origin, a_target, a_speed, a_gravity, a_location);
		}
	};
}
