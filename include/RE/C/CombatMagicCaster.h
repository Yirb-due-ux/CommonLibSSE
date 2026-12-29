#pragma once

#include "RE/B/BSPointerHandle.h"
#include "RE/C/CombatInventoryItem.h"
#include "RE/C/CombatObject.h"
#include "RE/N/NiSmartPointer.h"

namespace RE
{
	class CombatController;
	class CombatProjectileAimController;
	class MagicItem;

	class CombatMagicCaster : public CombatObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatMagicCaster;
		inline static constexpr auto VTABLE = VTABLE_CombatMagicCaster;

#ifndef SKYRIM_SUPPORT_AE
		// Resolve a nonzero handle first. The direct pointer is borrowed from the controller's cache.
		struct Target
		{
			ActorHandle handle{};                // 00
			Actor*      cachedActor{ nullptr };  // 08
		};
		static_assert(offsetof(Target, handle) == 0x00);
		static_assert(offsetof(Target, cachedActor) == 0x08);
		static_assert(sizeof(Target) == 0x10);
#endif

		~CombatMagicCaster() override;  // 00

		// override (CombatObject)
		void SaveGame(BGSSaveGameBuffer* a_buf) override;  // 03
		void LoadGame(BGSLoadGameBuffer* a_buf) override;  // 04

		// add
		virtual CombatInventoryItem::CATEGORY GetCategory() = 0;                                                // 05
		virtual bool                          CheckStartCast(CombatController* a_combatController);             // 06
		virtual bool                          CheckStopCast(CombatController* a_combatController);              // 07
		virtual float                         CalcCastMagicChance(CombatController* a_combatController) const;  // 08
		virtual float                         CalcMagicHoldTime(CombatController* a_combatController) const;    // 09
#ifdef SKYRIM_SUPPORT_AE
		virtual void* GetMagicTarget(CombatController* a_combatController) const;  // 0A
#else
		virtual Target GetMagicTarget(CombatController* a_combatController) const;  // 0A
#endif
		virtual void NotifyStartCast(CombatController* a_combatController);               // 0B
		virtual void NotifyStopCast(CombatController* a_combatController);                // 0C
		virtual void SetupAimController(CombatProjectileAimController* a_aimController);  // 0D

		bool CheckTargetValid(const CombatController* a_combatController)
		{
#ifdef SKYRIM_SUPPORT_AE
			using func_t = bool* (*)(CombatMagicCaster*, const CombatController*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(43956, 45348) };
#else
			using func_t = bool (*)(CombatMagicCaster*, const CombatController*);
			static REL::Relocation<func_t> func{ REL::ID(43956) };  // CombatMagicCaster::CheckTargetValid, SE 0x782330
#endif
			return func(this, a_combatController);
		}

		static bool CheckTargetValid(const CombatController* a_combatController, Actor* a_target, const CombatInventoryItemMagic* a_inventoryItem)
		{
#ifdef SKYRIM_SUPPORT_AE
			using func_t = bool* (*)(const CombatController*, Actor*, const CombatInventoryItemMagic*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(43952, 45343) };
#else
			using func_t = bool (*)(const CombatController*, Actor*, const CombatInventoryItemMagic*);
			static REL::Relocation<func_t> func{ REL::ID(43952) };  // CombatMagicCaster::CheckTargetValid, SE 0x781F00
#endif
			return func(a_combatController, a_target, a_inventoryItem);
		}

		// members
		NiPointer<CombatInventoryItemMagic> inventoryItem;  // 10
		MagicItem*                          magicItem;      // 18
	};
	static_assert(sizeof(CombatMagicCaster) == 0x20);
}
