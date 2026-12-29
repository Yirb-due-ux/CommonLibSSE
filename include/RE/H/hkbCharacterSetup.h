#pragma once

#include "RE/H/hkArray.h"
#include "RE/H/hkRefPtr.h"
#include "RE/H/hkReferencedObject.h"

namespace RE
{
	class hkaMirroredSkeleton;
	class hkaSkeleton;
	class hkaSkeletonMapper;
	class hkbAnimationBindingSet;
	class hkbCharacterData;
	class hkbSymbolIdMap;
	class hkCriticalSection;

	class hkbCharacterSetup : public hkReferencedObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbCharacterSetup;
		inline static constexpr auto VTABLE = VTABLE_hkbCharacterSetup;

		// members
		hkArray<hkRefPtr<const hkaSkeletonMapper>> retargetingSkeletonMappers;        // 10
		hkRefPtr<const hkaSkeleton>                animationSkeleton;                 // 20
		hkRefPtr<const hkaSkeletonMapper>          ragdollToAnimationSkeletonMapper;  // 28
		hkRefPtr<const hkaSkeletonMapper>          animationToRagdollSkeletonMapper;  // 30
		hkRefPtr<hkbAnimationBindingSet>           animationBindingSet;               // 38
		hkRefPtr<hkbCharacterData>                 data;                              // 40
#ifndef SKYRIM_SUPPORT_AE
		// SE A23F8E caches the mirrored skeleton. A23DC1 releases the final reference.
		mutable hkRefPtr<hkaMirroredSkeleton> mirroredSkeleton;        // 48
		hkRefPtr<hkbSymbolIdMap>              characterPropertyIdMap;  // 50
#else
		hkRefPtr<const hkaSkeleton>           unscaledAnimationSkeleton;  // 48
		mutable hkRefPtr<hkaMirroredSkeleton> mirroredSkeleton;           // 50
		hkRefPtr<hkbSymbolIdMap>              characterPropertyIdMap;     // 58
		mutable hkCriticalSection*            criticalSection;            // 60
#endif
	};
#ifndef SKYRIM_SUPPORT_AE
	static_assert(offsetof(hkbCharacterSetup, animationSkeleton) == 0x20);
	static_assert(offsetof(hkbCharacterSetup, data) == 0x40);
	static_assert(offsetof(hkbCharacterSetup, mirroredSkeleton) == 0x48);
	static_assert(offsetof(hkbCharacterSetup, characterPropertyIdMap) == 0x50);
	static_assert(sizeof(hkbCharacterSetup) == 0x58);
#else
	static_assert(sizeof(hkbCharacterSetup) == 0x68);
#endif
}
