#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkArray.h"
#	include "RE/H/hkReferencedObject.h"
#	include "RE/H/hkbExpressionData.h"

// Expression records shared by evaluation nodes.
namespace RE
{
	// SE 1.5.97 C4AB0 registers members at 16FF040.
	class hkbExpressionDataArray : public hkReferencedObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbExpressionDataArray;
		inline static constexpr auto VTABLE = VTABLE_hkbExpressionDataArray;

		hkbExpressionDataArray(const hkbExpressionDataArray&) = delete;
		hkbExpressionDataArray& operator=(const hkbExpressionDataArray&) = delete;
		~hkbExpressionDataArray() override;  // 00

		hkArray<hkbExpressionData> expressionsData;  // 10
	};
	static_assert(offsetof(hkbExpressionDataArray, expressionsData) == 0x10);
	static_assert(sizeof(hkbExpressionDataArray) == 0x20);
}
#endif
