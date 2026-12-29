#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkArray.h"
#	include "RE/H/hkbModifier.h"

// Expressions and their runtime event history.
namespace RE
{
	class hkbCompiledExpressionSet;
	class hkbExpressionDataArray;

	// SE 1.5.97 C3E50 registers members at 1700030.
	struct hkbEvaluateExpressionModifierInternalExpressionData
	{
		bool raisedEvent;             // 00
		bool wasTrueInPreviousFrame;  // 01
	};
	static_assert(offsetof(hkbEvaluateExpressionModifierInternalExpressionData, raisedEvent) == 0x00);
	static_assert(offsetof(hkbEvaluateExpressionModifierInternalExpressionData, wasTrueInPreviousFrame) == 0x01);
	static_assert(sizeof(hkbEvaluateExpressionModifierInternalExpressionData) == 0x02);

	// SE 1.5.97 C3DE0 registers members at 1704980.
	class hkbEvaluateExpressionModifier : public hkbModifier
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbEvaluateExpressionModifier;
		inline static constexpr auto VTABLE = VTABLE_hkbEvaluateExpressionModifier;

		hkbEvaluateExpressionModifier(const hkbEvaluateExpressionModifier&) = delete;
		hkbEvaluateExpressionModifier& operator=(const hkbEvaluateExpressionModifier&) = delete;
		~hkbEvaluateExpressionModifier() override;  // 00

		hkbExpressionDataArray*                                      expressions;              // 50
		hkbCompiledExpressionSet*                                    compiledExpressionSet;    // 58
		hkArray<hkbEvaluateExpressionModifierInternalExpressionData> internalExpressionsData;  // 60
	};
	static_assert(offsetof(hkbEvaluateExpressionModifier, expressions) == 0x50);
	static_assert(offsetof(hkbEvaluateExpressionModifier, compiledExpressionSet) == 0x58);
	static_assert(offsetof(hkbEvaluateExpressionModifier, internalExpressionsData) == 0x60);
	static_assert(sizeof(hkbEvaluateExpressionModifier) == 0x70);
}
#endif
