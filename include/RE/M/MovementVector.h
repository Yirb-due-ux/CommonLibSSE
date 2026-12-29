#pragma once

#include <cstddef>

#include "RE/N/NiPoint3.h"

// The movement controller stores direction as Euler angles in radians alongside a scalar speed.
namespace RE
{
	class MovementVector
	{
	public:
		constexpr MovementVector() noexcept = default;

		constexpr MovementVector(const NiPoint3& a_eulerAngles, float a_speed) noexcept :
			eulerAngles(a_eulerAngles),
			speed(a_speed)
		{}

		[[nodiscard]] constexpr const NiPoint3& QEulerAngles() const noexcept { return eulerAngles; }
		[[nodiscard]] constexpr float           QSpeed() const noexcept { return speed; }

		constexpr void SetEulerAngles(const NiPoint3& a_eulerAngles) noexcept { eulerAngles = a_eulerAngles; }
		constexpr void SetSpeed(float a_speed) noexcept { speed = a_speed; }

		// members
		NiPoint3 eulerAngles{};  // 00
		float    speed{ 0.0F };  // 0C
	};
	static_assert(sizeof(MovementVector) == 0x10);
	static_assert(alignof(MovementVector) == 0x4);
	static_assert(offsetof(MovementVector, speed) == 0xC);
}
