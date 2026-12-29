#include "RE/C/CombatBehaviorTreeNode.h"

#include <cstring>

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
		if (!root || root == a_child || a_child->IsTreeRoot() || IsLink()) {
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
		if (a_children.empty() || children || childCount || IsLink()) {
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
			if (!branch || branch == root || branch->IsTreeRoot()) {
				return;
			}
			for (std::uint32_t j = 0; j < i; ++j) {
				if (a_children[j]->GetRoot() == branch) {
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
