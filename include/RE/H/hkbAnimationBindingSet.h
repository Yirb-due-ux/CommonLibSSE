#pragma once

#include "RE/H/hkArray.h"
#include "RE/H/hkReferencedObject.h"

namespace RE
{
	template <class T>
	class hkRefPtr;

	class hkbAnimationBindingWithTriggers;
	class hkbAssetBundle;

	class hkbAnimationBindingSet : public hkReferencedObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbAnimationBindingSet;
		inline static constexpr auto VTABLE = VTABLE_hkbAnimationBindingSet;

		// members
		hkArray<hkbAnimationBindingWithTriggers*> bindings;  // 10
#ifdef SKYRIM_SUPPORT_AE
		hkArray<hkRefPtr<hkbAssetBundle>> assetBundles;  // 20
#endif
	};
	static_assert(offsetof(hkbAnimationBindingSet, bindings) == 0x10);
#ifdef SKYRIM_SUPPORT_AE
	static_assert(sizeof(hkbAnimationBindingSet) == 0x30);
#else
	// Skyrim SE 1.5.97 AEDFAA and 9FBDA0 allocate only the ordinary binding array.
	static_assert(sizeof(hkbAnimationBindingSet) == 0x20);
#endif
}
