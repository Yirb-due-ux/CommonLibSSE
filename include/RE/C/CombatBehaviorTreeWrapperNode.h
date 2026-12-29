#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/C/CombatBehaviorTreeNode.h"

namespace RE
{
	// Engine-owned value wrappers forward slots 01 through 08 to the node at +28.
	class CombatBehaviorTreeWrapperNode : public CombatBehaviorTreeNode
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatBehaviorTreeWrapperNode;

		const char* GetName() const override;                                                                // 01
		void        Enter(CombatBehaviorThread* a_thread) override;                                          // 02
		void        Exit(CombatBehaviorThread* a_thread) override;                                           // 03
		void        Update(CombatBehaviorThread* a_thread) override;                                         // 04
		void        Abort(CombatBehaviorThread* a_thread) override;                                          // 05
		void        SaveGame(CombatBehaviorThread* a_thread, BGSSaveFormBuffer* a_saveGameBuffer) override;  // 06
		void        LoadGame(CombatBehaviorThread* a_thread, BGSLoadFormBuffer* a_loadGameBuffer) override;  // 07
		bool        Validate(const CombatBehaviorTreeNode* a_node) override;                                 // 08

		// members
		CombatBehaviorTreeNode* wrapped;  // 28 - separate dispatch target, outside the child array

	private:
		using CombatBehaviorTreeNode::VTABLE;
	};
	static_assert(offsetof(CombatBehaviorTreeWrapperNode, wrapped) == 0x28);
	static_assert(sizeof(CombatBehaviorTreeWrapperNode) == 0x30);
}
#endif
