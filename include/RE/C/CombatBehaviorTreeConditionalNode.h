#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/A/ActorState.h"
#	include "RE/C/CombatBehaviorTreeNode.h"

namespace RE
{
	// Identify each native condition by RTTI. GetType returns the same name for different layouts.
	// A false predicate only overwrites the thread status when setFailureOnFalse is set.
	class CombatBehaviorTreeEquipCondition : public CombatBehaviorTreeNode
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatBehaviorTreeConditionalNode_CombatBehaviorExpression_CombatBehaviorMemberFunc_CombatBehaviorEquipContext_bool____cdecl_CombatBehaviorEquipContext_____void_const___ptr64_____;
		inline static constexpr auto VTABLE = VTABLE_CombatBehaviorTreeConditionalNode_CombatBehaviorExpression_CombatBehaviorMemberFunc_CombatBehaviorEquipContext_bool_CombatBehaviorEquipContext____void____;

		const std::byte predicate[8];       // 28
		const bool      setFailureOnFalse;  // 30
	};
	static_assert(offsetof(CombatBehaviorTreeEquipCondition, setFailureOnFalse) == 0x30);
	static_assert(sizeof(CombatBehaviorTreeEquipCondition) == 0x38);

	class CombatBehaviorTreeFlyStateCondition : public CombatBehaviorTreeNode
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatBehaviorTreeConditionalNode_CombatBehaviorExpression_CombatBehaviorBinaryExpression_CombatBehaviorMemberFunc_Actor_FLY_STATE____cdecl_ActorState_____void_const___ptr64__FLY_STATE_OpEquals_____;
		inline static constexpr auto VTABLE = VTABLE_CombatBehaviorTreeConditionalNode_CombatBehaviorExpression_CombatBehaviorBinaryExpression_CombatBehaviorMemberFunc_Actor_FLY_STATE_ActorState____void___FLY_STATE_OpEquals___;

		const std::byte predicate[8];       // 28
		const FLY_STATE expectedState;      // 30
		const std::byte unk34[4];           // 34 - copied with the expression
		const bool      setFailureOnFalse;  // 38
	};
	static_assert(offsetof(CombatBehaviorTreeFlyStateCondition, expectedState) == 0x30);
	static_assert(offsetof(CombatBehaviorTreeFlyStateCondition, setFailureOnFalse) == 0x38);
	static_assert(sizeof(CombatBehaviorTreeFlyStateCondition) == 0x40);

	class CombatBehaviorTreeSearchPriorityCondition : public CombatBehaviorTreeNode
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatBehaviorTreeConditionalNode_CombatBehaviorExpression_CombatBehaviorBinaryExpression_CombatBehaviorMemberFunc_CombatBehaviorContextSearch_unsigned_int____cdecl_CombatBehaviorContextSearch_____void_const___ptr64__unsigned_int_OpGreaterThan_____;
		inline static constexpr auto VTABLE = VTABLE_CombatBehaviorTreeConditionalNode_CombatBehaviorExpression_CombatBehaviorBinaryExpression_CombatBehaviorMemberFunc_CombatBehaviorContextSearch_unsignedint_CombatBehaviorContextSearch____void___unsignedint_OpGreaterThan___;

		const std::byte     predicate[8];       // 28
		const std::uint32_t threshold;          // 30 - strict unsigned comparison (priority > threshold)
		const std::byte     unk34[4];           // 34 - copied with the expression
		const bool          setFailureOnFalse;  // 38
	};
	static_assert(offsetof(CombatBehaviorTreeSearchPriorityCondition, threshold) == 0x30);
	static_assert(offsetof(CombatBehaviorTreeSearchPriorityCondition, setFailureOnFalse) == 0x38);
	static_assert(sizeof(CombatBehaviorTreeSearchPriorityCondition) == 0x40);
}
#endif
