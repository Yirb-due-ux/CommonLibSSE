#pragma once

#ifndef SKYRIM_SUPPORT_AE
namespace RE
{
	class hkaRaycastInterface;
	class hkbCharacter;

	class BSIFootIkRaycastInterfaceDB
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSIFootIkRaycastInterfaceDB;
		inline static constexpr auto VTABLE = VTABLE_BSIFootIkRaycastInterfaceDB;

		virtual ~BSIFootIkRaycastInterfaceDB() = default;                               // 00
		virtual hkaRaycastInterface* RequestImpl(const hkbCharacter* a_character) = 0;  // 01
		virtual float                GetPhysicsToAnimConversionImpl() const = 0;        // 02
	};
	static_assert(sizeof(BSIFootIkRaycastInterfaceDB) == 0x8);
}
#endif
