#pragma once

#include "RE/B/BSFixedString.h"
#include "RE/B/BSTHashMap.h"
#include "RE/B/BSTSingleton.h"

namespace RE
{
	class CombatBehaviorTree;

	class CombatBehaviorTreeManager : public BSTSingletonImplicit<CombatBehaviorTreeManager>
	{
	public:
		[[nodiscard]] static CombatBehaviorTreeManager* GetSingleton()
		{
			using func_t = decltype(&CombatBehaviorTreeManager::GetSingleton);
			static REL::Relocation<func_t> func{ RELOCATION_ID(32551, 33306) };
			return func();
		}

#ifndef SKYRIM_SUPPORT_AE
		// Registration can precede root installation.
		[[nodiscard]] const CombatBehaviorTree* FindTree(const BSFixedString& a_name) const
		{
			using func_t = decltype(&CombatBehaviorTreeManager::FindTree);
			static REL::Relocation<func_t> func{ REL::ID(46272) };  // CombatBehaviorTreeManager::FindTree, SE 0x7C7E70
			return func(this, a_name);
		}
#endif

		// members
		BSTHashMap<BSFixedString, CombatBehaviorTree*> trees;  // 00
	};
	static_assert(sizeof(CombatBehaviorTreeManager) == 0x30);
}
