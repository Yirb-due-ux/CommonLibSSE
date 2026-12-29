#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/B/bhkSerializable.h"
#	include "RE/H/hkpConstraintInstance.h"

namespace RE
{
	// SE 1.5.97: read the stored endpoints of an engine-owned constraint without changing references.
	class bhkConstraint : public bhkSerializable
	{
	public:
		inline static constexpr auto RTTI = RTTI_bhkConstraint;
		inline static constexpr auto Ni_RTTI = NiRTTI_bhkConstraint;
		inline static constexpr auto VTABLE = VTABLE_bhkConstraint;

		// Both pointers are borrowed. Removing the constraint from the world can clear B.
		[[nodiscard]] const hkpEntity* GetEntityA() const noexcept { return GetEntity(0); }
		[[nodiscard]] const hkpEntity* GetEntityB() const noexcept { return GetEntity(1); }

	private:
		// SE 0xDE9E80 and 0xDE9EA0 return null when the Havok instance has not been assigned.
		[[nodiscard]] const hkpEntity* GetEntity(std::size_t a_index) const noexcept
		{
			const auto* instance = static_cast<const hkpConstraintInstance*>(referencedObject.get());
			return instance ? instance->entities[a_index] : nullptr;
		}
	};
	static_assert(offsetof(bhkConstraint, referencedObject) == 0x10);
	static_assert(offsetof(hkpConstraintInstance, entities[0]) == 0x28);
	static_assert(offsetof(hkpConstraintInstance, entities[1]) == 0x30);
	static_assert(sizeof(bhkConstraint) == 0x20);
}
#endif
