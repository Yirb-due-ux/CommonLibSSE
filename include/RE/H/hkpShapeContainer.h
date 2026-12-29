#pragma once

#include "RE/C/CFilter.h"

namespace RE
{
	class hkpShapeContainer
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkpShapeContainer;
		inline static constexpr auto VTABLE = VTABLE_hkpShapeContainer;

		enum class ReferencePolicy
		{
			kIgnore,
			kIncrement
		};

		virtual ~hkpShapeContainer();  // 00

		// add
		[[nodiscard]] virtual std::int32_t GetNumChildShapes() const;                   // 01
		[[nodiscard]] virtual hkpShapeKey  GetFirstKey() const = 0;                     // 02
		[[nodiscard]] virtual hkpShapeKey  GetNextKey(hkpShapeKey a_oldKey) const = 0;  // 03
#ifdef SKYRIM_SUPPORT_AE
		[[nodiscard]] virtual CFilter GetCollisionFilterInfo(hkpShapeKey a_key) const;  // 04 - { return 0; }
#else
		[[nodiscard]] virtual std::uint32_t GetCollisionFilterInfoImpl(hkpShapeKey a_key) const;  // 04
#endif
		virtual const hkpShape*    GetChildShape(hkpShapeKey a_key, hkpShapeBuffer& a_buffer) const = 0;  // 05
		[[nodiscard]] virtual bool IsWeldingEnabled() const;                                              // 06 - { return true; }

#ifndef SKYRIM_SUPPORT_AE
		// The native slot returns a raw word in EAX. Keep the typed filter for callers.
		[[nodiscard]] CFilter GetCollisionFilterInfo(hkpShapeKey a_key) const
		{
			return CFilter{ GetCollisionFilterInfoImpl(a_key) };
		}
#endif
	};
	static_assert(sizeof(hkpShapeContainer) == 0x8);
}
