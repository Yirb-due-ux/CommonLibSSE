#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkbModifier.h"

// Samples speed for a movement state, direction and requested goal speed.
namespace RE
{
	// SE 1.5.97 D24F0 registers members at 1736050.
	class BSSpeedSamplerModifier : public hkbModifier
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSSpeedSamplerModifier;
		inline static constexpr auto VTABLE = VTABLE_BSSpeedSamplerModifier;

		BSSpeedSamplerModifier(const BSSpeedSamplerModifier&) = delete;
		BSSpeedSamplerModifier& operator=(const BSSpeedSamplerModifier&) = delete;
		~BSSpeedSamplerModifier() override;  // 00

		void Update(const hkbContext& a_context, float a_timestep) override;  // 05 - SE 0xADD430

		std::int32_t state;      // 50
		float        direction;  // 54
		float        goalSpeed;  // 58
		float        speedOut;   // 5C
	};
	static_assert(offsetof(BSSpeedSamplerModifier, state) == 0x50);
	static_assert(offsetof(BSSpeedSamplerModifier, direction) == 0x54);
	static_assert(offsetof(BSSpeedSamplerModifier, goalSpeed) == 0x58);
	static_assert(offsetof(BSSpeedSamplerModifier, speedOut) == 0x5C);
	static_assert(sizeof(BSSpeedSamplerModifier) == 0x60);
}
#endif
