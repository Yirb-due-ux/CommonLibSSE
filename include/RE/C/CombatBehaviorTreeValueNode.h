#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/C/CombatBehaviorTreeWrapperNode.h"
#	include "RE/C/CombatInventoryItem.h"
#	include "RE/M/MagicSystem.h"

namespace RE
{
	// View a native value node without reproducing its compiler-specific expression payload.
	template <class T>
		requires(std::is_same_v<T, std::uint32_t> || std::is_same_v<T, float>)
	class CombatBehaviorTreeValueNode : public CombatBehaviorTreeWrapperNode
	{
	public:
		inline static constexpr auto RTTI = std::is_same_v<T, float> ? RTTI_CombatBehaviorTreeValueNode_float_ : RTTI_CombatBehaviorTreeValueNode_unsigned_int_;

		const BSFixedString& GetType() override;  // 09
		// Evaluation can change equipment state. Call only during the matching combat dispatch.
		virtual T GetValue() = 0;  // 0A - EAX for unsigned values, XMM0 for floats
	};
	static_assert(sizeof(CombatBehaviorTreeValueNode<std::uint32_t>) == 0x30);
	static_assert(sizeof(CombatBehaviorTreeValueNode<float>) == 0x30);

	// Only the three literal specializations store a scalar at +30. Keep native virtual dispatch.
	template <class T, class Expr>
	class CombatBehaviorTreeValueNodeT;

	template <>
	class CombatBehaviorTreeValueNodeT<std::uint32_t, int> : public CombatBehaviorTreeValueNode<std::uint32_t>
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatBehaviorTreeValueNodeT_unsigned_int_int_;
		inline static constexpr auto VTABLE = VTABLE_CombatBehaviorTreeValueNodeT_unsignedint_int_;

		const int value;  // 30
	};
	using CombatBehaviorTreeIntValueNode = CombatBehaviorTreeValueNodeT<std::uint32_t, int>;
	static_assert(offsetof(CombatBehaviorTreeIntValueNode, value) == 0x30);
	static_assert(sizeof(CombatBehaviorTreeIntValueNode) == 0x38);

	template <>
	class CombatBehaviorTreeValueNodeT<std::uint32_t, CombatInventoryItem::TYPE> : public CombatBehaviorTreeValueNode<std::uint32_t>
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatBehaviorTreeValueNodeT_unsigned_int_CombatInventoryItem__TYPE_;
		inline static constexpr auto VTABLE = VTABLE_CombatBehaviorTreeValueNodeT_unsignedint_CombatInventoryItem__TYPE_;

		const CombatInventoryItem::TYPE value;  // 30
	};
	using CombatBehaviorTreeEquipmentValueNode = CombatBehaviorTreeValueNodeT<std::uint32_t, CombatInventoryItem::TYPE>;
	static_assert(offsetof(CombatBehaviorTreeEquipmentValueNode, value) == 0x30);
	static_assert(sizeof(CombatBehaviorTreeEquipmentValueNode) == 0x38);

	template <>
	class CombatBehaviorTreeValueNodeT<std::uint32_t, MagicSystem::CastingType> : public CombatBehaviorTreeValueNode<std::uint32_t>
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatBehaviorTreeValueNodeT_unsigned_int_MagicSystem__CastingType_;
		inline static constexpr auto VTABLE = VTABLE_CombatBehaviorTreeValueNodeT_unsignedint_MagicSystem__CastingType_;

		const MagicSystem::CastingType value;  // 30
	};
	using CombatBehaviorTreeCastingValueNode = CombatBehaviorTreeValueNodeT<std::uint32_t, MagicSystem::CastingType>;
	static_assert(offsetof(CombatBehaviorTreeCastingValueNode, value) == 0x30);
	static_assert(sizeof(CombatBehaviorTreeCastingValueNode) == 0x38);
}
#endif
