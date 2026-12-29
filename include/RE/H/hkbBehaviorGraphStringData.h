#pragma once

#include "RE/H/hkArray.h"
#include "RE/H/hkReferencedObject.h"
#include "RE/H/hkStringPtr.h"

namespace RE
{
	class hkbBehaviorGraphStringData : public hkReferencedObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbBehaviorGraphStringData;
		inline static constexpr auto VTABLE = VTABLE_hkbBehaviorGraphStringData;

		~hkbBehaviorGraphStringData() override = default;  // 00

		// members
		hkArray<hkStringPtr> eventNames;              // 10
		hkArray<hkStringPtr> attributeNames;          // 20
		hkArray<hkStringPtr> variableNames;           // 30
		hkArray<hkStringPtr> characterPropertyNames;  // 40
	};
	static_assert(offsetof(hkbBehaviorGraphStringData, eventNames) == 0x10);
	static_assert(offsetof(hkbBehaviorGraphStringData, attributeNames) == 0x20);
	static_assert(offsetof(hkbBehaviorGraphStringData, variableNames) == 0x30);
	static_assert(offsetof(hkbBehaviorGraphStringData, characterPropertyNames) == 0x40);
	static_assert(sizeof(hkbBehaviorGraphStringData) == 0x50);
}
