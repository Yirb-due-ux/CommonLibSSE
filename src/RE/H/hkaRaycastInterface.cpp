#include "RE/H/hkaRaycastInterface.h"

#ifndef SKYRIM_SUPPORT_AE
namespace RE
{
	__declspec(noinline) bool hkaRaycastInterface::CastRayWithOptionalFilter(hkaRaycastInterface& a_receiver, const hkVector4& a_from, const hkVector4& a_to, const std::uint32_t* a_filter, float& a_fraction, hkVector4& a_normal)
	{
		if (a_filter) {
			return a_receiver.CastRay(a_from, a_to, *a_filter, a_fraction, a_normal);
		}
		return a_receiver.CastRay(a_from, a_to, a_fraction, a_normal);
	}
}
#endif
