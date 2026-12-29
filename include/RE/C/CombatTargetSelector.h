#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/B/BSPointerHandle.h"
#	include "RE/C/CombatObject.h"

namespace RE
{
	// Both standard and fixed selectors register with a controller before selection.
	class CombatController;

	class CombatTargetSelector : public CombatObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatTargetSelector;
		inline static constexpr auto VTABLE = VTABLE_CombatTargetSelector;

		enum class Flag : std::uint32_t
		{
			kActive = 1 << 0,
			kTargetInvalid = 1 << 1
		};

		~CombatTargetSelector() override;                           // 00
		std::uint32_t GetObjectType() override;                     // 02
		void          SaveGame(BGSSaveGameBuffer* a_buf) override;  // 03
		void          LoadGame(BGSLoadGameBuffer* a_buf) override;  // 04

		// Only call during selection while attached. Retaining the selector does not retain its controller.
		virtual void        Update();            // 05
		virtual ActorHandle SelectTarget() = 0;  // 06

		// members
		CombatController*                 controller;  // 10 - cleared when the controller detaches its selectors
		ActorHandle                       target;      // 18
		std::uint32_t                     priority;    // 1C
		REX::EnumSet<Flag, std::uint32_t> flags;       // 20
		std::uint32_t                     pad24;       // 24
	};
	static_assert(offsetof(CombatTargetSelector, controller) == 0x10);
	static_assert(offsetof(CombatTargetSelector, target) == 0x18);
	static_assert(offsetof(CombatTargetSelector, priority) == 0x1C);
	static_assert(offsetof(CombatTargetSelector, flags) == 0x20);
	static_assert(sizeof(CombatTargetSelector) == 0x28);
}
#endif
