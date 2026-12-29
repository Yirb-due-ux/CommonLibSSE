#pragma once

#include "RE/A/AITimeStamp.h"
#include "RE/A/AITimer.h"
#include "RE/B/BSTArray.h"
#include "RE/N/NiSmartPointer.h"

namespace RE
{
	class BGSEquipSlot;
	class CombatController;
	class CombatInventoryItem;
	class CombatObject;
	class TESObjectWEAP;
	class TESForm;

	struct CombatEquipment
	{
	public:
		// members
		BSTArray<NiPointer<CombatInventoryItem>> items;  // 00
#ifdef SKYRIM_SUPPORT_AE
		std::uint32_t slot;          // 18
		float         maxRange;      // 1C
		float         optimalRange;  // 20
		float         minRange;      // 24
		float         score;         // 28
#else
		std::uint32_t slotMask;       // 18 - union of the items' race slot masks
		float         score;          // 1C
		float         maxRange;       // 20 - lowest accepted maximum range, initialized from fCombatMaximumRange
		float         optimalRange;   // 24 - lowest accepted optimal range, initialized from fCombatMaximumRange
		float         requiredRange;  // 28 - threshold for an item's maximum range
#endif
	};
	static_assert(sizeof(CombatEquipment) == 0x30);
#ifndef SKYRIM_SUPPORT_AE
	static_assert(offsetof(CombatEquipment, slotMask) == 0x18);
	static_assert(offsetof(CombatEquipment, score) == 0x1C);
	static_assert(offsetof(CombatEquipment, maxRange) == 0x20);
	static_assert(offsetof(CombatEquipment, optimalRange) == 0x24);
	static_assert(offsetof(CombatEquipment, requiredRange) == 0x28);
#endif

	struct CombatEquippedItem
	{
	public:
		// members
		NiPointer<CombatInventoryItem> item;       // 00
		AITimeStamp                    equipTime;  // 08
	};
	static_assert(sizeof(CombatEquippedItem) == 0x10);

	class CombatInventory
	{
	public:
#ifndef SKYRIM_SUPPORT_AE
		// SE 0x817CB0 (48463). Empty sets can leave a prior selection with new extents.
		// Preserve negative results and leave selection updates to the engine.
		[[nodiscard]] float QRawMaxRange() const
		{
			return selectedMaxRange - actorExtents;
		}
#endif

		// members
		CombatController*                        parentController;   // 000
		BSTArray<NiPointer<CombatInventoryItem>> inventoryItems[7];  // 008 - inserted in descending score order on SE
		BSTArray<TESForm*>                       unk0B0;             // 0B0
		BSTArray<TESForm*>                       unk0C8;             // 0C8
		BSTArray<BGSEquipSlot*>*                 raceEquipSlots;     // 0E0 - borrowed from TESRace on SE
		std::uint64_t                            unk0E8;             // 0E8 - map?
		std::uint32_t                            unk0F0;             // 0F0
		std::uint32_t                            unk0F4;             // 0F4
		std::uint32_t                            unk0F8;             // 0F8
		std::uint32_t                            unk0FC;             // 0FC
		std::uint64_t                            unk100;             // 100
		std::uint64_t                            unk108;             // 108
		std::uint64_t                            unk110;             // 110
		CombatEquipment                          unk118;             // 118
		CombatEquipment                          unk148;             // 148
		BSTArray<CombatEquippedItem>             equippedItems;      // 178
		std::int32_t                             unk190;             // 190
		AITimer                                  equippedTimer;      // 194
#ifdef SKYRIM_SUPPORT_AE
		std::uint32_t unk19C;  // 19C
		std::uint32_t unk1A0;  // 1A0
		std::uint32_t unk1A4;  // 1A4
#else
		float selectedMaxRange;   // 19C - includes actorExtents, distinct from maximumRange at 1B8
		float lowerOptimalRange;  // 1A0
		float upperOptimalRange;  // 1A4
#endif
		float actorExtents;              // 1A8
		float actorCollisionExtents;     // 1AC
		float minimumEffectiveDistance;  // 1B0
		float maximumEffectiveDistance;  // 1B4
		float maximumRange;              // 1B8
		float optimalRange;              // 1BC
		float minimumRange;              // 1C0
		bool  dirty;                     // 1C4
	};
	static_assert(sizeof(CombatInventory) == 0x1C8);
#ifndef SKYRIM_SUPPORT_AE
	static_assert(offsetof(CombatInventory, raceEquipSlots) == 0xE0);
	static_assert(offsetof(CombatInventory, unk118) == 0x118);
	static_assert(offsetof(CombatInventory, unk148) == 0x148);
	static_assert(offsetof(CombatInventory, equippedItems) == 0x178);
	static_assert(offsetof(CombatInventory, selectedMaxRange) == 0x19C);
	static_assert(offsetof(CombatInventory, lowerOptimalRange) == 0x1A0);
	static_assert(offsetof(CombatInventory, upperOptimalRange) == 0x1A4);
	static_assert(offsetof(CombatInventory, actorExtents) == 0x1A8);
	static_assert(offsetof(CombatInventory, maximumRange) == 0x1B8);
#endif
}
