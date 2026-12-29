#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkArray.h"
#	include "RE/H/hkReferencedObject.h"

// Reverse Polish notation tokens and the first token index of each compiled expression.
namespace RE
{
	// SE 1.5.97 C3200 registers members at 1DFB360.
	struct hkbCompiledExpressionSetToken
	{
		enum class TokenType : std::int8_t
		{
			kNone = 0,
			kOperator = 1,
			kNumber = 2,
			kVariableIndex = 3,
			kOpeningParen = 4,
			kClosingParen = 5,
			kComma = 6,
			kCharacterPropertyIndex = 7
		};

		enum class Operator : std::int8_t
		{
			kNop = 0,
			kRand01 = 1,
			kLogicalNot = 2,
			kUnaryMinus = 3,
			kUnaryPlus = 4,
			kSin = 5,
			kCos = 6,
			kAsin = 7,
			kAcos = 8,
			kSqrt = 9,
			kFabs = 10,
			kCeil = 11,
			kFloor = 12,
			kSqrtinv = 13,
			kMul = 14,
			kDiv = 15,
			kAdd = 16,
			kSub = 17,
			kLogicalOr = 18,
			kLogicalAnd = 19,
			kEq = 20,
			kNeq = 21,
			kLt = 22,
			kGt = 23,
			kLeq = 24,
			kGeq = 25,
			kPow = 26,
			kMax2 = 27,
			kMin2 = 28,
			kRandrange = 29,
			kAtan2approx = 30,
			kClamp = 31,
			kMod = 32,
			kDeg2rad = 33,
			kRad2deg = 34,
			kCosd = 35,
			kSind = 36,
			kAcosd = 37,
			kAsind = 38,
			kAtan2approxd = 39,
			kSign = 40,
			kLerp = 41,
			kClerp = 42,
			kCond = 43
		};

		float        data;       // 00
		TokenType    type;       // 04
		Operator     operation;  // 05
		std::uint8_t pad06[2];   // 06
	};
	static_assert(offsetof(hkbCompiledExpressionSetToken, data) == 0x00);
	static_assert(offsetof(hkbCompiledExpressionSetToken, type) == 0x04);
	static_assert(offsetof(hkbCompiledExpressionSetToken, operation) == 0x05);
	static_assert(sizeof(hkbCompiledExpressionSetToken) == 0x08);

	// SE 1.5.97 C3190 registers members at 17013E0.
	class hkbCompiledExpressionSet : public hkReferencedObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbCompiledExpressionSet;
		inline static constexpr auto VTABLE = VTABLE_hkbCompiledExpressionSet;

		hkbCompiledExpressionSet(const hkbCompiledExpressionSet&) = delete;
		hkbCompiledExpressionSet& operator=(const hkbCompiledExpressionSet&) = delete;
		~hkbCompiledExpressionSet() override;  // 00

		hkArray<hkbCompiledExpressionSetToken> rpn;                   // 10
		hkArray<std::int32_t>                  expressionToRpnIndex;  // 20
		std::int8_t                            numExpressions;        // 30
		std::uint8_t                           pad31[7];              // 31
	};
	static_assert(offsetof(hkbCompiledExpressionSet, rpn) == 0x10);
	static_assert(offsetof(hkbCompiledExpressionSet, expressionToRpnIndex) == 0x20);
	static_assert(offsetof(hkbCompiledExpressionSet, numExpressions) == 0x30);
	static_assert(sizeof(hkbCompiledExpressionSet) == 0x38);
}
#endif
