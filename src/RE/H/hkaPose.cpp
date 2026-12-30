#include "RE/H/hkaPose.h"

#include "REL/Relocation.h"

#ifndef SKYRIM_SUPPORT_AE
namespace RE
{
	const hkQsTransform& hkaPose::GetBoneModelSpace(std::int32_t a_index) const
	{
		constexpr std::uint32_t kModelDirty = 0x2;
		if ((boneFlags[a_index] & kModelDirty) == 0) {
			return modelPose[a_index];
		}

		static REL::Relocation<decltype(&hkaPose::GetBoneModelSpace)> calculate{ REL::ID(56598) };  // CalculateBoneModelSpace, SE 0x9C46D0
		return calculate(this, a_index);
	}

	hkQsTransform& hkaPose::AccessBoneModelSpace(std::int32_t a_index, Propagate a_propagate)
	{
		static REL::Relocation<decltype(&hkaPose::AccessBoneModelSpace)> func{ REL::ID(56588) };  // AccessBoneModelSpace, SE 0x9C3CE0
		return func(this, a_index, a_propagate);
	}
}
#endif
