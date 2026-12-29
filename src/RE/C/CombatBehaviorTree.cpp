#include "RE/C/CombatBehaviorTree.h"

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/C/CombatBehaviorController.h"
#	include "RE/C/CombatBehaviorTreeNode.h"
#endif

namespace RE
{
#ifndef SKYRIM_SUPPORT_AE
	CombatBehaviorTreeNode* CombatBehaviorTree::CreateLink(const char* a_treeName)
	{
		if (!a_treeName) {
			return nullptr;
		}
		using func_t = decltype(&CombatBehaviorTree::CreateLink);
		static REL::Relocation<func_t> func{ REL::ID(46262) };  // CombatBehaviorTree::CreateLink, SE 0x7C7890
		return func(a_treeName);
	}
#endif

	CombatBehaviorTree::TreeBuilder* CombatBehaviorTree::TreeBuilder::AppendLastNode(const TreeBuilder& a_other)
	{
#ifndef SKYRIM_SUPPORT_AE
		auto node = a_other.GetNode();
		if (!node || !node->GetRoot()) {
			return nullptr;
		}
#endif
		using func_t = decltype(&CombatBehaviorTree::TreeBuilder::AppendLastNode);
		static REL::Relocation<func_t> func{ RELOCATION_ID(46255, 47510) };
		return func(this, a_other);
	}

	void CombatBehaviorTree::CreateTree(CombatBehaviorTreeNode* a_node)
	{
#ifndef SKYRIM_SUPPORT_AE
		if (!a_node || root || a_node->parent || a_node->IsTreeRoot()) {
			return;
		}
#endif
		using func_t = decltype(&CombatBehaviorTree::CreateTree);
		static REL::Relocation<func_t> func{ RELOCATION_ID(46263, 47518) };
		func(this, a_node);
	}

	CombatBehaviorTree::TreeBuilder* CombatBehaviorTree::AddNode(TreeBuilder* a_out, const char* a_name, CombatBehaviorTreeNode* a_node)
	{
#ifndef SKYRIM_SUPPORT_AE
		if (!a_out || !a_node || a_out->nodeArray.capacity() != 0) {
			return nullptr;
		}
#endif
		using func_t = decltype(&CombatBehaviorTree::AddNode);
		static REL::Relocation<func_t> func{ RELOCATION_ID(46261, 47516) };
		return func(a_out, a_name, a_node);
	}

	Actor* CombatBehaviorTree::GetAttacker()
	{
#ifndef SKYRIM_SUPPORT_AE
		if (!CombatBehaviorController::GetCurrentCombatController()) {
			return nullptr;
		}
#endif
		using func_t = decltype(&CombatBehaviorTree::GetAttacker);
		static REL::Relocation<func_t> func{ RELOCATION_ID(46264, 47519) };
		return func();
	}

	Actor* CombatBehaviorTree::GetTarget()
	{
#ifndef SKYRIM_SUPPORT_AE
		if (!CombatBehaviorController::GetCurrentCombatController()) {
			return nullptr;
		}
#endif
		using func_t = decltype(&CombatBehaviorTree::GetTarget);
		static REL::Relocation<func_t> func{ RELOCATION_ID(46265, 47520) };
		return func();
	}
}
