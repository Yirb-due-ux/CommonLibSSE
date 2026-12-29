#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/C/CombatBehaviorTreeWrapperNode.h"

namespace RE
{
	// View a native value node without reproducing its compiler-specific expression payload.
	template <class T>
		requires(std::is_same_v<T, std::uint32_t> || std::is_same_v<T, float>)
	class CombatBehaviorTreeValueNode : public CombatBehaviorTreeWrapperNode
	{
	public:
		inline static constexpr auto RTTI = std::is_same_v<T, float> ? RTTI_CombatBehaviorTreeValueNode_float_ : RTTI_CombatBehaviorTreeValueNode_unsigned_int_;

		// Only evaluate during the corresponding combat dispatch, with its required context alive.
		const BSFixedString& GetType() override;  // 09
		virtual T            GetValue() = 0;      // 0A - EAX for unsigned values, XMM0 for floats
	};
	static_assert(sizeof(CombatBehaviorTreeValueNode<std::uint32_t>) == 0x30);
	static_assert(sizeof(CombatBehaviorTreeValueNode<float>) == 0x30);
}
#endif
