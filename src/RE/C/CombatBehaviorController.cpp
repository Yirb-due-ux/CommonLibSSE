#include "RE/C/CombatBehaviorController.h"

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/A/Actor.h"
#	include "RE/C/CombatBehaviorThread.h"
#	include "RE/C/CombatController.h"
#	include "RE/T/TLSData.h"
#endif

namespace RE
{
#ifndef SKYRIM_SUPPORT_AE
	CombatBehaviorThread* CombatBehaviorController::GetCurrentThread()
	{
		auto tls = GetStaticTLSData();
		return tls ? tls->combatAIThread : nullptr;
	}

	TESCombatStyle* CombatBehaviorController::GetCurrentCombatStyle()
	{
		auto controller = GetCurrentCombatController();
		return controller ? controller->combatStyle : nullptr;
	}

	NiPointer<Actor> CombatBehaviorController::GetCurrentAttackerRef()
	{
		// Non-const handle lookup clears the stored handle on failure.
		const auto* controller = GetCurrentCombatController();
		if (!controller) {
			return {};
		}
		return controller->handleCount ? controller->cachedAttacker : controller->attackerHandle.get();
	}

	NiPointer<Actor> CombatBehaviorController::GetCurrentTargetRef()
	{
		const auto* controller = GetCurrentCombatController();
		if (!controller) {
			return {};
		}
		return controller->handleCount ? controller->cachedTarget : controller->targetHandle.get();
	}
#endif

	Actor* CombatBehaviorController::GetCurrentAttacker()
	{
#ifndef SKYRIM_SUPPORT_AE
		if (!GetCurrentCombatController()) {
			return nullptr;
		}
#endif
		using func_t = decltype(&CombatBehaviorController::GetCurrentAttacker);
		static REL::Relocation<func_t> func{ RELOCATION_ID(46114, 47379) };
		return func();
	}

	CombatController* CombatBehaviorController::GetCurrentCombatController()
	{
#ifndef SKYRIM_SUPPORT_AE
		auto thread = GetCurrentThread();
		return thread && thread->controller ? thread->controller->combatController : nullptr;
#else
		using func_t = decltype(&CombatBehaviorController::GetCurrentCombatController);
		static REL::Relocation<func_t> func{ RELOCATION_ID(46113, 47378) };
		return func();
#endif
	}

	CombatGroup* CombatBehaviorController::GetCurrentCombatGroup()
	{
#ifndef SKYRIM_SUPPORT_AE
		auto controller = GetCurrentCombatController();
		return controller ? controller->combatGroup : nullptr;
#else
		using func_t = decltype(&CombatBehaviorController::GetCurrentCombatGroup);
		static REL::Relocation<func_t> func{ RELOCATION_ID(46112, 47377) };
		return func();
#endif
	}

	CombatInventory* CombatBehaviorController::GetCurrentCombatInventory()
	{
#ifndef SKYRIM_SUPPORT_AE
		auto controller = GetCurrentCombatController();
		return controller ? controller->inventory : nullptr;
#else
		using func_t = decltype(&CombatBehaviorController::GetCurrentCombatInventory);
		static REL::Relocation<func_t> func{ RELOCATION_ID(46111, 47376) };
		return func();
#endif
	}

	CombatState* CombatBehaviorController::GetCurrentCombatState()
	{
#ifndef SKYRIM_SUPPORT_AE
		auto controller = GetCurrentCombatController();
		return controller ? controller->state : nullptr;
#else
		using func_t = decltype(&CombatBehaviorController::GetCurrentCombatState);
		static REL::Relocation<func_t> func{ RELOCATION_ID(46110, 47375) };
		return func();
#endif
	}
}
