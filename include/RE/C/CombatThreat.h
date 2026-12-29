#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/A/AITimeStamp.h"
#	include "RE/B/BSPointerHandle.h"
#	include "RE/C/CombatObject.h"
#	include "RE/N/NiPoint3.h"

namespace RE
{
	// A retained threat can change or outlive its map entry. Its cached physics pointers are borrowed.
	class NiAVObject;
	class bhkRigidBody;

	class CombatThreat : public CombatObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatThreat;
		inline static constexpr auto VTABLE = VTABLE_CombatThreat;

		~CombatThreat() override;                                   // 00
		std::uint32_t GetObjectType() override;                     // 02
		void          SaveGame(BGSSaveGameBuffer* a_buf) override;  // 03
		void          LoadGame(BGSLoadGameBuffer* a_buf) override;  // 04

		// SE 0x7B7500 tests the approach direction only, without a collision test.
		[[nodiscard]] bool CheckVelocityDirection(const NiPoint3& a_position) const
		{
			return (a_position - location).Dot(linearVelocity) > 0.0F;
		}

		// members
		FormID          threatID;           // 10 - can be cleared on removal
		ObjectRefHandle threatRef;          // 14
		NiPoint3        location;           // 18
		NiPoint3        angle;              // 24
		float           radius;             // 30 - includes the threat buffer
		float           estimatedDamage;    // 34
		float           range;              // 38
		float           coneAngle;          // 3C
		AITimeStamp     expirationTime;     // 40
		ObjectRefHandle shooter;            // 44
		NiAVObject*     cachedRoot;         // 48
		bhkRigidBody*   cachedBody;         // 50 - may be stale after a root change
		NiPoint3        linearVelocity;     // 58
		AITimeStamp     velocityTimeStamp;  // 64 - read by the velocity check, not necessarily refreshed
	};
	static_assert(offsetof(CombatThreat, threatID) == 0x10);
	static_assert(offsetof(CombatThreat, location) == 0x18);
	static_assert(offsetof(CombatThreat, estimatedDamage) == 0x34);
	static_assert(offsetof(CombatThreat, expirationTime) == 0x40);
	static_assert(offsetof(CombatThreat, shooter) == 0x44);
	static_assert(offsetof(CombatThreat, cachedRoot) == 0x48);
	static_assert(offsetof(CombatThreat, cachedBody) == 0x50);
	static_assert(offsetof(CombatThreat, linearVelocity) == 0x58);
	static_assert(offsetof(CombatThreat, velocityTimeStamp) == 0x64);
	static_assert(sizeof(CombatThreat) == 0x68);
}
#endif
