#pragma once

#include "RE/B/BSFixedString.h"
#include "RE/B/BSTArray.h"
#include "RE/B/BSTHashMap.h"
#ifndef SKYRIM_SUPPORT_AE
#	include "RE/N/NiSmartPointer.h"
#endif

namespace RE
{
	class Actor;
	class CombatBehaviorResource;
	class CombatBehaviorThread;
	class CombatController;
	class CombatGroup;
	class CombatInventory;
	class CombatState;
#ifndef SKYRIM_SUPPORT_AE
	class TESCombatStyle;
#endif

	class CombatBehaviorController
	{
	public:
#ifndef SKYRIM_SUPPORT_AE
		// TLS changes during nested dispatch. Borrowed pointers expire with the active combat context.
		[[nodiscard]] static CombatBehaviorThread* GetCurrentThread();
		[[nodiscard]] static TESCombatStyle*       GetCurrentCombatStyle();

		// Keep the actor alive independently of the controller's handle cache.
		[[nodiscard]] static NiPointer<Actor> GetCurrentAttackerRef();
		[[nodiscard]] static NiPointer<Actor> GetCurrentTargetRef();
#endif

		static Actor*            GetCurrentAttacker();
		static CombatController* GetCurrentCombatController();
		static CombatGroup*      GetCurrentCombatGroup();
		static CombatInventory*  GetCurrentCombatInventory();
		static CombatState*      GetCurrentCombatState();

		// members
		CombatBehaviorThread*                              defaultThread;     // 00
		BSTArray<CombatBehaviorThread*>                    activeThreads;     // 08
		CombatController*                                  combatController;  // 20
		BSTHashMap<BSFixedString, CombatBehaviorResource*> resources;         // 28
		BSTArray<CombatBehaviorThread*>                    queued;            // 58
		std::uint32_t                                      nextThreadID;      // 70
		std::uint32_t                                      pad74;             // 74
	};
#ifndef SKYRIM_SUPPORT_AE
	static_assert(offsetof(CombatBehaviorController, combatController) == 0x20);
#endif
	static_assert(sizeof(CombatBehaviorController) == 0x78);
}
