#pragma once

#include "RE/B/BSPointerHandle.h"
#include "RE/S/SyncQueueObj.h"

namespace RE
{
	class RefrInteraction : public SyncQueueObj
	{
	public:
		inline static constexpr auto RTTI = RTTI_RefrInteraction;
		inline static constexpr auto VTABLE = VTABLE_RefrInteraction;

		~RefrInteraction() override;  // 00

		// add
		virtual void Unk_02(void);      // 02 - { a_arg1 = g_invalidRefHandle; }
		virtual void Unk_03(void) = 0;  // 03
		virtual void Unk_04(void) = 0;  // 04
		virtual void Unk_05(void);      // 05 - { return 0xFFFFFFFF; }
		virtual void Unk_06(void);      // 06 - { return; }
		virtual void Unk_07(void);      // 07 - { return 1; }
		virtual void Unk_08(void);      // 08 - { unk18 = 1; return 0; }
		virtual void Unk_09(void);      // 09 - { unk18 = 0; return 1; }
		virtual void Unk_0A(void);      // 0A - { return; }
		virtual void Unk_0B(void);      // 0B - { return 1; }
		virtual void Unk_0C(void);      // 0C - { return; }
		virtual void Unk_0D(void) = 0;  // 0D
		virtual void Unk_0E(void) = 0;  // 0E
		virtual void Unk_0F(void) = 0;  // 0F

		// members
#ifndef SKYRIM_SUPPORT_AE
		// SE 6E4BF0 stores the target reference first. MountInteraction reads it at 696090.
		ObjectRefHandle targetRefr;  // 10
		ActorHandle     actor;       // 14
#else
		ActorHandle     actor;       // 10
		ObjectRefHandle targetRefr;  // 14
#endif
		bool          synced;  // 18
		std::uint8_t  pad19;   // 19
		std::uint16_t pad1A;   // 1A
		std::uint32_t pad1C;   // 1C
	};
#ifndef SKYRIM_SUPPORT_AE
	static_assert(offsetof(RefrInteraction, targetRefr) == 0x10);
	static_assert(offsetof(RefrInteraction, actor) == 0x14);
#else
	static_assert(offsetof(RefrInteraction, actor) == 0x10);
	static_assert(offsetof(RefrInteraction, targetRefr) == 0x14);
#endif
	static_assert(offsetof(RefrInteraction, synced) == 0x18);
	static_assert(sizeof(RefrInteraction) == 0x20);
}
