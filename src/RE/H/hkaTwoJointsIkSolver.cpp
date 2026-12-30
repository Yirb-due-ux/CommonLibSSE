#include "RE/H/hkaTwoJointsIkSolver.h"

#include "REL/Relocation.h"

#ifndef SKYRIM_SUPPORT_AE
namespace RE
{
	bool hkaTwoJointsIkSolver::Solve(const Setup& a_setup, hkaPose& a_pose)
	{
		// SE 1.5.97 returns hkBool through caller-owned storage in RCX.
		using func_t = std::uint8_t* (*)(std::uint8_t*, const Setup&, hkaPose&);
		static REL::Relocation<func_t> func{ REL::ID(56601) };  // Solve, SE 0x9C4A90
		std::uint8_t                   result{};
		func(std::addressof(result), a_setup, a_pose);
		return result != 0;
	}
}
#endif
