#pragma once

#include "RE/C/CombatInventoryItemMagic.h"

namespace RE
{
	class CombatMagicCasterOffensive;

	template <class InventoryItem, class MagicCaster>
#ifdef SKYRIM_SUPPORT_AE
	class CombatInventoryItemMagicT : public CombatInventoryItemMagic
#else
	class CombatInventoryItemMagicT : public InventoryItem
#endif
	{
	public:
		~CombatInventoryItemMagicT() override;  // 00
#ifndef SKYRIM_SUPPORT_AE

	private:
		// Each inventory and caster pair has its own native type and table.
		using InventoryItem::RTTI;
		using InventoryItem::VTABLE;
#endif
	};
#ifdef SKYRIM_SUPPORT_AE
	static_assert(sizeof(CombatInventoryItemMagicT<void*, void*>) == 0x50);
#else
	static_assert(sizeof(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>) == 0x50);
#endif
}
