#pragma once
#include "RE/H/hkReferencedObject.h"

// SE 1.5.97: the transition filters at A195B3 and A19933 consume AL from slot 3.
namespace RE
{
	class hkbContext;

	class hkbCondition : public hkReferencedObject
	{
	public:
		inline static constexpr auto        RTTI = RTTI_hkbCondition;
		inline static constexpr auto        VTABLE = VTABLE_hkbCondition;
		inline static constexpr std::size_t kIsTrueSlot = 3;

		~hkbCondition() override;  // 00

		virtual bool IsTrue(const hkbContext& a_context) const = 0;  // 03
	};
	static_assert(sizeof(hkbCondition) == 0x10);
}
