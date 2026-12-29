#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkStringPtr.h"

// An expression with assignment targets and event history.
namespace RE
{
	// SE 1.5.97 C4B80 registers members at 1DF8B10.
	struct hkbExpressionData
	{
		enum class ExpressionEventMode : std::int8_t
		{
			kSendOnce = 0,
			kSendOnTrue = 1,
			kSendOnFalseToTrue = 2,
			kSendEveryFrameOnceTrue = 3
		};

		hkStringPtr         expression;               // 00
		std::int32_t        assignmentVariableIndex;  // 08
		std::int32_t        assignmentEventIndex;     // 0C
		ExpressionEventMode eventMode;                // 10
		bool                raisedEvent;              // 11
		bool                wasTrueInPreviousFrame;   // 12
		std::uint8_t        pad13[5];                 // 13
	};
	static_assert(offsetof(hkbExpressionData, expression) == 0x00);
	static_assert(offsetof(hkbExpressionData, assignmentVariableIndex) == 0x08);
	static_assert(offsetof(hkbExpressionData, assignmentEventIndex) == 0x0C);
	static_assert(offsetof(hkbExpressionData, eventMode) == 0x10);
	static_assert(offsetof(hkbExpressionData, raisedEvent) == 0x11);
	static_assert(offsetof(hkbExpressionData, wasTrueInPreviousFrame) == 0x12);
	static_assert(sizeof(hkbExpressionData) == 0x18);
}
#endif
