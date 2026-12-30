#include "RE/H/hkbFootIkDriverInfo.h"

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkTypeInfo.h"
#	include "REL/Relocation.h"

#	include <new>
#	include <stdexcept>

namespace RE
{
	hkbFootIkDriverInfo::Borrowed::Borrowed(const hkbFootIkDriverInfo& a_source, std::span<Leg> a_legs)
	{
		if (a_legs.size() > hkArray<Leg>::kCapacityMask) {
			throw std::length_error("Too many Foot IK legs");
		}

		// This SE finish-loaded-object routine starts the native lifetime on supplied storage.
		static REL::Relocation<hkTypeInfo::Finish> finish{ REL::ID(58001) };  // Finish, SE 0xA012E0
		finish(_storage, 1);
		auto& info = Get();
		info.referenceCount = 1;
		info.legs._data = a_legs.data();
		info.legs._size = static_cast<std::int32_t>(a_legs.size());
		info.legs._capacityAndFlags = static_cast<std::int32_t>(hkArray<Leg>::kDontDeallocFlag | a_legs.size());
		info.raycastDistanceUp = a_source.raycastDistanceUp;
		info.raycastDistanceDown = a_source.raycastDistanceDown;
		info.originalGroundHeightMS = a_source.originalGroundHeightMS;
		info.verticalOffset = a_source.verticalOffset;
		info.collisionFilterInfo = a_source.collisionFilterInfo;
		info.forwardAlignFraction = a_source.forwardAlignFraction;
		info.sidewaysAlignFraction = a_source.sidewaysAlignFraction;
		info.sidewaysSampleWidth = a_source.sidewaysSampleWidth;
		info.lockFeetWhenPlanted = a_source.lockFeetWhenPlanted;
		info.useCharacterUpVector = a_source.useCharacterUpVector;
		info.isQuadrupedNarrow = a_source.isQuadrupedNarrow;
	}

	hkbFootIkDriverInfo::Borrowed::~Borrowed()
	{
		static REL::Relocation<hkTypeInfo::Cleanup> cleanup{ REL::ID(58002) };  // Cleanup, SE 0xA01300
		cleanup(_storage);
	}

	hkbFootIkDriverInfo& hkbFootIkDriverInfo::Borrowed::Get() & noexcept
	{
		return *std::launder(reinterpret_cast<hkbFootIkDriverInfo*>(_storage));
	}
}
#endif
