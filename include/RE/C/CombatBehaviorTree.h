#pragma once

#include "RE/B/BSFixedString.h"
#include "RE/B/BSTArray.h"

namespace RE
{
	class Actor;
	class CombatBehaviorTreeNode;

	class CombatBehaviorTree
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatBehaviorTree;
		inline static constexpr auto VTABLE = VTABLE_CombatBehaviorTree;

		class TreeBuilder
		{
		public:
#ifndef SKYRIM_SUPPORT_AE
			[[nodiscard]] CombatBehaviorTreeNode* GetNode() const
			{
				return nodeArray.empty() ? nullptr : nodeArray.front();
			}
#endif
			// Appends the root reached from the other builder's first entry.
			TreeBuilder* AppendLastNode(const TreeBuilder& a_other);

			// members
			BSTArray<CombatBehaviorTreeNode*> nodeArray;  // 00
		};
		static_assert(sizeof(TreeBuilder) == 0x18);

#ifdef SKYRIM_SUPPORT_AE
		virtual void Initialize();  // 00
#else
		// The manager registers a tree by address before the derived type installs its root.
		CombatBehaviorTree(const CombatBehaviorTree&) = delete;
		CombatBehaviorTree& operator=(const CombatBehaviorTree&) = delete;
		virtual void        Initialize() = 0;  // 00
#endif

		void CreateTree(CombatBehaviorTreeNode* a_node);

#ifndef SKYRIM_SUPPORT_AE
		// Returns a fresh node. The caller must attach it or destroy it, even if a later step fails.
		[[nodiscard]] static CombatBehaviorTreeNode* CreateLink(const char* a_treeName);
#endif

		// The output builder must be fresh. The native constructor overwrites its array storage.
		static TreeBuilder* AddNode(TreeBuilder* a_out, const char* a_name, CombatBehaviorTreeNode* a_node);
		static Actor*       GetAttacker();
		static Actor*       GetTarget();

		// members
		BSFixedString name;  // 08
#ifdef SKYRIM_SUPPORT_AE
		CombatBehaviorTreeNode* root;  // 10
#else
		CombatBehaviorTreeNode* root{ nullptr };  // 10

	protected:
		CombatBehaviorTree() = default;
		// Native trees have separate exit callbacks. There is no virtual destructor slot.
		~CombatBehaviorTree() = default;
#endif
	};
#ifndef SKYRIM_SUPPORT_AE
	static_assert(offsetof(CombatBehaviorTree, name) == 0x08);
	static_assert(offsetof(CombatBehaviorTree, root) == 0x10);
#endif
	static_assert(sizeof(CombatBehaviorTree) == 0x18);
}
