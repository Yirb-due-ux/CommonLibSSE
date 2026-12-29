#pragma once

#include "RE/H/hkArray.h"
#include "RE/H/hkReferencedObject.h"
#include "RE/H/hkStringPtr.h"

namespace RE
{
	class hkbProjectStringData : public hkReferencedObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbProjectStringData;
		inline static constexpr auto VTABLE = VTABLE_hkbProjectStringData;

		// members
		hkArray<hkStringPtr> animationFilenames;  // 10
		hkArray<hkStringPtr> behaviorFilenames;   // 20
		hkArray<hkStringPtr> characterFilenames;  // 30
		hkArray<hkStringPtr> eventNames;          // 40
		hkStringPtr          animationPath;       // 50
		hkStringPtr          behaviorPath;        // 58
		hkStringPtr          characterPath;       // 60
#ifndef SKYRIM_SUPPORT_AE
		// SE C7490 registers nine members, with the source path next to the character path.
		hkStringPtr fullPathToSource;  // 68
		hkStringPtr rootPath;          // 70
#else
		hkStringPtr scriptsPath;       // 68
		hkStringPtr fullPathToSource;  // 70
		hkStringPtr rootPath;          // 78
#endif
	};
#ifndef SKYRIM_SUPPORT_AE
	static_assert(offsetof(hkbProjectStringData, fullPathToSource) == 0x68);
	static_assert(offsetof(hkbProjectStringData, rootPath) == 0x70);
	static_assert(sizeof(hkbProjectStringData) == 0x78);
#else
	static_assert(sizeof(hkbProjectStringData) == 0x80);
#endif
}
