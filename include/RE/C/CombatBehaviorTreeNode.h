#pragma once

#include "RE/B/BSFixedString.h"
#include "RE/B/BSTArray.h"

namespace RE
{
	class BGSLoadFormBuffer;
	class BGSSaveFormBuffer;
	class CombatBehaviorThread;

	class CombatBehaviorTreeNode
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatBehaviorTreeNode;
		inline static constexpr auto VTABLE = VTABLE_CombatBehaviorTreeNode;

#ifndef SKYRIM_SUPPORT_AE
		// The native destructor deletes every child. A shallow copy would share that responsibility.
		CombatBehaviorTreeNode() noexcept :
			parent(nullptr), children(nullptr), childCount(0)
		{}
		CombatBehaviorTreeNode(const CombatBehaviorTreeNode&) = delete;
		CombatBehaviorTreeNode& operator=(const CombatBehaviorTreeNode&) = delete;
#endif

		virtual ~CombatBehaviorTreeNode();  // 00

#ifdef SKYRIM_SUPPORT_AE
		virtual const BSFixedString& GetName();  // 01
#else
		// Nullable text. Wrappers dispatch to their wrapped node.
		virtual const char* GetName() const;  // 01
#endif
		virtual void                 Enter(CombatBehaviorThread* a_thread);                                          // 02
		virtual void                 Exit(CombatBehaviorThread* a_thread);                                           // 03
		virtual void                 Update(CombatBehaviorThread* a_thread);                                         // 04
		virtual void                 Abort(CombatBehaviorThread* a_thread);                                          // 05
		virtual void                 SaveGame(CombatBehaviorThread* a_thread, BGSSaveFormBuffer* a_saveGameBuffer);  // 06
		virtual void                 LoadGame(CombatBehaviorThread* a_thread, BGSLoadFormBuffer* a_loadGameBuffer);  // 07
		virtual bool                 Validate(const CombatBehaviorTreeNode* a_node);                                 // 08
		virtual const BSFixedString& GetType();                                                                      // 09

#ifndef SKYRIM_SUPPORT_AE
		// Child lookup compares the stored interned name, not a wrapper's forwarded GetName().
		[[nodiscard]] CombatBehaviorTreeNode* FindChild(const BSFixedString& a_name) const;
		[[nodiscard]] std::int32_t            FindChildIndex(const BSFixedString& a_name) const;
		[[nodiscard]] CombatBehaviorTreeNode* GetRoot() noexcept;
		[[nodiscard]] bool                    IsTreeRoot() const;
		[[nodiscard]] bool                    IsLink() const;
#endif

		// Install once. The native parent takes ownership of the attached nodes.
		void AddChild(CombatBehaviorTreeNode* a_child);
		void AddChildren(const BSTArray<CombatBehaviorTreeNode*>& a_children);

		// members
		BSFixedString            name;        // 08
		CombatBehaviorTreeNode*  parent;      // 10
		CombatBehaviorTreeNode** children;    // 18
		std::uint32_t            childCount;  // 20
		std::uint32_t            pad24;       // 24
	};
#ifndef SKYRIM_SUPPORT_AE
	static_assert(offsetof(CombatBehaviorTreeNode, name) == 0x08);
	static_assert(offsetof(CombatBehaviorTreeNode, parent) == 0x10);
	static_assert(offsetof(CombatBehaviorTreeNode, children) == 0x18);
	static_assert(offsetof(CombatBehaviorTreeNode, childCount) == 0x20);
#endif
	static_assert(sizeof(CombatBehaviorTreeNode) == 0x28);
}
