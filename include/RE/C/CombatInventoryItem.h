#pragma once

#include "RE/A/ActorValues.h"
#include "RE/C/CombatObject.h"

namespace RE
{
	class BGSLoadGameBuffer;
	class BGSSaveGameBuffer;
	class CombatController;
	class TESBoundObject;
	class TESForm;
	class BGSEquipSlot;

	struct CombatInventoryItemResource
	{
	public:
		// members
		ActorValue actorValue;  // 00
		float      value;       // 04
	};
	static_assert(sizeof(CombatInventoryItemResource) == 0x8);

	class CombatInventoryItemSlot
	{
	public:
		// members
		BGSEquipSlot* equipSlot;  // 00 - borrowed
#ifdef SKYRIM_SUPPORT_AE
		std::uint32_t slot;  // 08
#else
		std::uint32_t slotMask;  // 08 - bits index the race's equip slots, including parent slots
#endif
	};
	static_assert(sizeof(CombatInventoryItemSlot) == 0x10);
	static_assert(offsetof(CombatInventoryItemSlot, equipSlot) == 0x00);
#ifndef SKYRIM_SUPPORT_AE
	static_assert(offsetof(CombatInventoryItemSlot, slotMask) == 0x08);
#endif

	class CombatInventoryItem : public CombatObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatInventoryItem;
		inline static constexpr auto VTABLE = VTABLE_CombatInventoryItem;

		enum class TYPE
		{
			kNone = 0,
			kMelee,
			kRanged,
			kShield,
			kOneHandedBlock = kShield,
			kMagic,
			kShout,
			kStaff,
			kPotion,
			kScroll,
			kTorch
		};

		enum class CATEGORY
		{
			kTotal = 7
		};

		~CombatInventoryItem() override;  // 00

		// override (CombatObject)
		void SaveGame(BGSSaveGameBuffer* a_buf) override;  // 03
		void LoadGame(BGSLoadGameBuffer* a_buf) override;  // 04

		// add
		virtual float GetMinRange();      // 05 - { return 0.0; }
		virtual float GetMaxRange();      // 06 - { return 0.0; }
		virtual float GetOptimalRange();  // 07 - { return 0.0; }
		virtual float GetEquipRange();    // 08 - { return FLT_MAX; }
		virtual TYPE  GetType();          // 09
#ifdef SKYRIM_SUPPORT_AE
		virtual TYPE GetEquipType(BGSEquipSlot a_slot);  // 0A - { return GetType(); }
#else
		// Pass the original race slot. Melee, ranged and magic compare its address.
		virtual TYPE GetEquipType(BGSEquipSlot* a_slot);  // 0A
#endif
		virtual CATEGORY             GetCategory() = 0;                                     // 0B
		virtual float                CalculateScore(CombatController* a_controller) = 0;    // 0C
		virtual CombatInventoryItem* Clone() = 0;                                           // 0D
		virtual bool                 CheckBusy(CombatController* a_controller);             // 0E
		virtual bool                 CheckShouldEquip(CombatController* a_controller);      // 0F - { return !a_controller->state->isFleeing; }
		virtual bool                 GetResource(CombatInventoryItemResource& a_resource);  // 10
		virtual void                 Equip(CombatController* a_controller);                 // 11
		virtual void                 Unequip(CombatController* a_controller);               // 12
		virtual bool                 IsValid();                                             // 13 - { return item != nullptr; }
#ifdef SKYRIM_SUPPORT_AE
		virtual void GetDescription(const char* a_dest, std::uint32_t a_size);  // 14
#else
		virtual void GetDescription(char* a_dest, std::uint32_t a_size);  // 14 - writable capacity in bytes
#endif

		// members
		TESForm*                item;       // 10
		float                   itemScore;  // 18
		std::uint32_t           unk1C;      // 1C
		CombatInventoryItemSlot itemSlot;   // 20
	};
	static_assert(sizeof(CombatInventoryItem) == 0x30);
	static_assert(offsetof(CombatInventoryItem, itemScore) == 0x18);
	static_assert(offsetof(CombatInventoryItem, itemSlot) == 0x20);
}
