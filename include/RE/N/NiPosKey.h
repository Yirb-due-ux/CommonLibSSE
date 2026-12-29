#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/N/NiAnimationKey.h"
#	include "RE/N/NiPoint3.h"

// Position keys and the per-segment coefficients used by the SE interpolators.
namespace RE
{
	class NiPosKey : public NiAnimationKey
	{
	public:
		NiPoint3 val;  // 04
	};
	static_assert(offsetof(NiPosKey, val) == 0x04);
	static_assert(sizeof(NiPosKey) == 0x10);

	class NiLinPosKey : public NiPosKey
	{};
	static_assert(sizeof(NiLinPosKey) == 0x10);

	// SE CF91C0 evaluates val + t * (outTangent + t * (quadratic + t * cubic)).
	class NiBezPosKey : public NiPosKey
	{
	public:
		NiPoint3 inTangent;   // 10
		NiPoint3 outTangent;  // 1C
		NiPoint3 quadratic;   // 28
		NiPoint3 cubic;       // 34
	};
	static_assert(offsetof(NiBezPosKey, inTangent) == 0x10);
	static_assert(offsetof(NiBezPosKey, outTangent) == 0x1C);
	static_assert(offsetof(NiBezPosKey, quadratic) == 0x28);
	static_assert(offsetof(NiBezPosKey, cubic) == 0x34);
	static_assert(sizeof(NiBezPosKey) == 0x40);

	// SE CFFAD0 reads three scalars. CFF590 evaluates the derived polynomial.
	class NiTCBPosKey : public NiPosKey
	{
	public:
		float    tension;     // 10
		float    continuity;  // 14
		float    bias;        // 18
		NiPoint3 inTangent;   // 1C
		NiPoint3 outTangent;  // 28
		NiPoint3 quadratic;   // 34
		NiPoint3 cubic;       // 40
	};
	static_assert(offsetof(NiTCBPosKey, tension) == 0x10);
	static_assert(offsetof(NiTCBPosKey, inTangent) == 0x1C);
	static_assert(offsetof(NiTCBPosKey, outTangent) == 0x28);
	static_assert(offsetof(NiTCBPosKey, quadratic) == 0x34);
	static_assert(offsetof(NiTCBPosKey, cubic) == 0x40);
	static_assert(sizeof(NiTCBPosKey) == 0x4C);
}
#endif
