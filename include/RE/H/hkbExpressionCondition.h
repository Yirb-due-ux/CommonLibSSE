#pragma once
#include "RE/H/hkRefPtr.h"
#include "RE/H/hkStringPtr.h"
#include "RE/H/hkbCondition.h"

// SE 1.5.97: C49E0 registers members at 1708190/17081B8. A24F80 reads the compiled set.
namespace RE
{
	class hkbCompiledExpressionSet;

	class hkbExpressionCondition : public hkbCondition
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbExpressionCondition;
		inline static constexpr auto VTABLE = VTABLE_hkbExpressionCondition;

		~hkbExpressionCondition() override;                       // 00
		bool IsTrue(const hkbContext& a_context) const override;  // 03

		hkStringPtr                        expression;             // 10
		hkRefPtr<hkbCompiledExpressionSet> compiledExpressionSet;  // 18
	};
	static_assert(offsetof(hkbExpressionCondition, expression) == 0x10);
	static_assert(offsetof(hkbExpressionCondition, compiledExpressionSet) == 0x18);
	static_assert(sizeof(hkbExpressionCondition) == 0x20);
}
