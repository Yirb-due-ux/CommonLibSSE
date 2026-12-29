#include "RE/C/CombatBehaviorTreeNode.h"

#include <cstring>

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/C/CombatBehaviorTreeWrapperNode.h"
#endif

namespace RE
{
#ifndef SKYRIM_SUPPORT_AE
	namespace
	{
		std::uintptr_t GetNodeTable(const CombatBehaviorTreeNode& a_node)
		{
			std::uintptr_t table;
			std::memcpy(&table, &a_node, sizeof(table));
			return table;
		}

		bool ForwardsEnter(const CombatBehaviorTreeNode& a_node)
		{
			// Only the wrapper family forwards Enter through +28. Conditions store a predicate there.
			static const auto forward = REL::ID(46316).address();  // CombatBehaviorTreeWrapperNode::Enter, SE 0x7C8F20
			const auto        table = reinterpret_cast<const std::uintptr_t*>(GetNodeTable(a_node));
			return table[2] == forward;
		}

		const CombatBehaviorTreeNode* GetDispatchTarget(const CombatBehaviorTreeNode& a_node)
		{
			auto node = &a_node;
			auto slow = node;
			while (ForwardsEnter(*node)) {
				node = static_cast<const CombatBehaviorTreeWrapperNode*>(node)->wrapped;
				if (!node || !ForwardsEnter(*node)) {
					return node;
				}
				node = static_cast<const CombatBehaviorTreeWrapperNode*>(node)->wrapped;
				slow = static_cast<const CombatBehaviorTreeWrapperNode*>(slow)->wrapped;
				if (!node || node == slow) {
					return nullptr;
				}
			}
			return node;
		}

		const CombatBehaviorTreeNode* GetAttachableTarget(const CombatBehaviorTreeNode& a_parent, const CombatBehaviorTreeNode& a_branch)
		{
			// Link::Enter jumps to a different tree. A wrapper must never own its dispatch target as a child.
			const auto parent = GetDispatchTarget(a_parent);
			if (!parent || parent->IsLink()) {
				return nullptr;
			}
			const auto child = GetDispatchTarget(a_branch);
			return child && child != parent && !child->IsTreeRoot() ? child : nullptr;
		}
	}

	bool CombatBehaviorTreeNode::IsTreeRoot() const
	{
		// The owning tree deletes this node even though it has no parent.
		static const auto table = VTABLE_CombatBehaviorTreeRootNode[0].address();  // SE 0x16921E8
		return GetNodeTable(*this) == table;
	}

	bool CombatBehaviorTreeNode::IsLink() const
	{
		// A link resolves a separate tree and must remain a leaf.
		static const auto table = VTABLE_CombatBehaviorTreeLinkNode[0].address();  // SE 0x1692240
		return GetNodeTable(*this) == table;
	}

	CombatBehaviorTreeNode* CombatBehaviorTreeNode::FindChild(const BSFixedString& a_name) const
	{
		using func_t = decltype(&CombatBehaviorTreeNode::FindChild);
		static REL::Relocation<func_t> func{ REL::ID(46306) };  // CombatBehaviorTreeNode::FindChild, SE 0x7C8E10
		return func(this, a_name);
	}

	std::int32_t CombatBehaviorTreeNode::FindChildIndex(const BSFixedString& a_name) const
	{
		using func_t = decltype(&CombatBehaviorTreeNode::FindChildIndex);
		static REL::Relocation<func_t> func{ REL::ID(46307) };  // CombatBehaviorTreeNode::FindChildIndex, SE 0x7C8E50
		return func(this, a_name);
	}

	CombatBehaviorTreeNode* CombatBehaviorTreeNode::GetRoot() noexcept
	{
		// The native builder follows parent pointers without checking for cycles.
		auto node = this;
		auto slow = this;
		while (node->parent) {
			node = node->parent;
			if (!node->parent) {
				return node;
			}
			node = node->parent;
			slow = slow->parent;
			if (node == slow) {
				return nullptr;
			}
		}
		return node;
	}
#endif

	void CombatBehaviorTreeNode::AddChild(CombatBehaviorTreeNode* a_child)
	{
#ifndef SKYRIM_SUPPORT_AE
		if (!a_child || a_child->parent || children || childCount) {
			return;
		}
		auto root = GetRoot();
		if (!root || root == a_child || !GetAttachableTarget(*this, *a_child)) {
			return;
		}
#endif
		using func_t = decltype(&CombatBehaviorTreeNode::AddChild);
		static REL::Relocation<func_t> func{ RELOCATION_ID(46304, 47548) };
		func(this, a_child);
	}

	void CombatBehaviorTreeNode::AddChildren(const BSTArray<CombatBehaviorTreeNode*>& a_children)
	{
#ifndef SKYRIM_SUPPORT_AE
		if (a_children.empty() || children || childCount) {
			return;
		}
		auto root = GetRoot();
		if (!root) {
			return;
		}

		// Attaching a root changes the next parent walk. Validate the whole batch before writing.
		for (std::uint32_t i = 0; i < a_children.size(); ++i) {
			auto child = a_children[i];
			auto branch = child ? child->GetRoot() : nullptr;
			if (!branch || branch == root) {
				return;
			}
			const auto target = GetAttachableTarget(*this, *branch);
			if (!target) {
				return;
			}
			for (std::uint32_t j = 0; j < i; ++j) {
				// Reject a wrapper and its separate target even when their parent chains differ.
				if (GetDispatchTarget(*a_children[j]->GetRoot()) == target) {
					return;
				}
			}
		}
#endif
		using func_t = decltype(&CombatBehaviorTreeNode::AddChildren);
		static REL::Relocation<func_t> func{ RELOCATION_ID(46305, 47549) };
		func(this, a_children);
	}
}
