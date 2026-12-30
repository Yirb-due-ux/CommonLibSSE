#pragma once

#include "RE/H/hkArray.h"
#include "RE/H/hkContactPoint.h"
#include "RE/H/hkpContactPointProperties.h"

namespace RE
{
#ifndef SKYRIM_SUPPORT_AE
	// Borrowed prefix of the SE 1.5.97 simple manager. Only its live contact IDs are readable.
	class hkpSimpleConstraintContactMgr
	{
	public:
		inline static constexpr auto    VTABLE = VTABLE_hkpSimpleConstraintContactMgr;
		inline static constexpr REL::ID GetContactPointID{ 61251 };            // SE 0xA9ED40
		inline static constexpr REL::ID GetContactPointPropertiesID{ 61252 };  // SE 0xA9ED70
		hkpSimpleConstraintContactMgr() = delete;
		hkpSimpleConstraintContactMgr(const hkpSimpleConstraintContactMgr&) = delete;
		hkpSimpleConstraintContactMgr& operator=(const hkpSimpleConstraintContactMgr&) = delete;

		// Check the concrete table first. The ID map and both results are valid only in the live callback.
		[[nodiscard]] bool IsActiveContactID(std::uint16_t a_id) const noexcept
		{
			static const auto simpleTable = VTABLE[0].address();  // SE 0x172FEC8
			if (reinterpret_cast<std::uintptr_t>(table) != simpleTable || type != 0) {
				return false;
			}
			return contactIds.data() && a_id < contactIds.size() && contactIds[a_id] != 0xFF;
		}

		[[nodiscard]] const hkContactPoint* GetContactPoint(std::uint16_t a_id) const
		{
			if (!IsActiveContactID(a_id)) {
				return nullptr;
			}
			using function = decltype(&hkpSimpleConstraintContactMgr::GetContactPoint);
			static REL::Relocation<function> get{ GetContactPointID };
			return get(this, a_id);
		}

		[[nodiscard]] const hkpContactPointProperties* GetContactPointProperties(std::uint16_t a_id) const
		{
			if (!IsActiveContactID(a_id)) {
				return nullptr;
			}
			using function = decltype(&hkpSimpleConstraintContactMgr::GetContactPointProperties);
			static REL::Relocation<function> get{ GetContactPointPropertiesID };
			return get(this, a_id);
		}

		const std::uintptr_t*       table;        // 00
		std::uint64_t               unk08;        // 08
		std::uint32_t               type;         // 10
		std::byte                   unk14[0x2C];  // 14
		const hkArray<std::uint8_t> contactIds;   // 40 - SE A9F740, A9FBF0, FF denotes a vacant ID
	};
	static_assert(offsetof(hkpSimpleConstraintContactMgr, type) == 0x10);
	static_assert(offsetof(hkpSimpleConstraintContactMgr, contactIds) == 0x40);
#endif
}
