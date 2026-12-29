#pragma once

#include "RE/H/hkArray.h"
#include "RE/H/hkQsTransform.h"
#include "RE/H/hkRefPtr.h"
#include "RE/H/hkReferencedObject.h"
#include "RE/H/hkStringPtr.h"
#include "RE/H/hkaBone.h"

namespace RE
{
	class hkLocalFrame;

	class hkaSkeleton : public hkReferencedObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkaSkeleton;
		inline static constexpr auto VTABLE = VTABLE_hkaSkeleton;

		struct LocalFrameOnBone
		{
			hkRefPtr<hkLocalFrame> localFrame;  // 00
#ifndef SKYRIM_SUPPORT_AE
			std::int32_t boneIndex;  // 08 - SE 1744348 is TYPE_INT32, unlike parentIndices.
#else
			std::int16_t  boneIndex;  // 08
			std::uint16_t pad0A;      // 0A
#endif
			std::uint32_t pad0C;  // 0C
		};
		static_assert(offsetof(LocalFrameOnBone, boneIndex) == 0x08);
		static_assert(sizeof(LocalFrameOnBone) == 0x10);

		~hkaSkeleton() override;  // 00

		// members
		hkStringPtr               name;             // 10
		hkArray<std::int16_t>     parentIndices;    // 18 - hkInt16
		hkArray<hkaBone>          bones;            // 28
		hkArray<hkQsTransform>    referencePose;    // 38
		hkArray<float>            referenceFloats;  // 48 - hkReal
		hkArray<hkStringPtr>      floatSlots;       // 58
		hkArray<LocalFrameOnBone> localFrames;      // 68
	};
	static_assert(offsetof(hkaSkeleton, bones) == 0x28);
	static_assert(offsetof(hkaSkeleton, referencePose) == 0x38);
	static_assert(offsetof(hkaSkeleton, localFrames) == 0x68);
	static_assert(sizeof(hkaSkeleton) == 0x78);
}
