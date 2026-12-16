#pragma once

#include "RE/H/hkbBehaviorGraphStringData.h"

namespace RE
{
	class hkbVariableInfo;
	class hkbEventInfo;
	union hkbVariableValue;
	class hkbVariableValueSet;

	class hkbBehaviorGraphData : public hkReferencedObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbBehaviorGraphData;
		inline static constexpr auto VTABLE = VTABLE_hkbBehaviorGraphData;

		virtual ~hkbBehaviorGraphData() = default;  // 00

		// members
		hkArray<float>           attributeDefaults;       // 10
		hkArray<hkbVariableInfo> variableInfos;           // 20
		hkArray<hkbVariableInfo> characterPropertyInfos;  // 30
		hkArray<hkbVariableInfo> eventInfos;              // 40
		// SE reflection 1704530/1704558 and A234B0: two separate arrays, indexed by root word.
		hkArray<hkbVariableValue>            wordMinVariableValues;  // 50
		hkArray<hkbVariableValue>            wordMaxVariableValues;  // 60
		hkbVariableValueSet*                 variableInitialValues;  // 70
		hkRefPtr<hkbBehaviorGraphStringData> stringData;             // 78
	};
	static_assert(offsetof(hkbBehaviorGraphData, variableInfos) == 0x20);
	static_assert(offsetof(hkbBehaviorGraphData, wordMinVariableValues) == 0x50);
	static_assert(offsetof(hkbBehaviorGraphData, wordMaxVariableValues) == 0x60);
	static_assert(offsetof(hkbBehaviorGraphData, stringData) == 0x78);
	static_assert(sizeof(hkbBehaviorGraphData) == 0x80);
}
