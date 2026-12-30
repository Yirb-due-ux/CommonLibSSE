#include "RE/H/hkaFootPlacementIkSolver.h"

#include "REL/Relocation.h"

#ifndef SKYRIM_SUPPORT_AE
namespace RE
{
	void hkaFootPlacementIkSolver::DoFootPlacement(const Input& a_input, Output& a_output, hkaPose& a_pose)
	{
		static REL::Relocation<decltype(&hkaFootPlacementIkSolver::DoFootPlacement)> func{ DoFootPlacementID };
		func(this, a_input, a_output, a_pose);
	}
}
#endif
