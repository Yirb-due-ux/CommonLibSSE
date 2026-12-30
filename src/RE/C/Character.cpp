#include "RE/C/Character.h"

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/T/TESRace.h"

namespace RE
{
	bool Character::GetMovementTypeData(std::uint32_t a_type, Movement::TypeData& a_out) const
	{
		static_assert(offsetof(Movement::TypeData, defaultData) == 0x08);
		if (a_type >= TESRace::MovementTypes::kTotal || REL::Module::get().version() != REL::Version{ 1, 5, 97, 0 }) {
			return false;
		}

		using func_t = decltype(&Character::GetMovementTypeData);
		static REL::Relocation<func_t> func{ REL::ID(36917) };  // GetMovementTypeData, SE 0x608100
		return func(this, a_type, a_out);
	}
}
#endif
