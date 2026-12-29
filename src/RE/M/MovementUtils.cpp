#include "RE/M/MovementUtils.h"

#include "RE/N/NiMatrix3.h"
#include "RE/N/NiPoint3.h"

#include <numbers>

// The movement controller treats lateral and longitudinal limits independently.
namespace RE::MovementUtils
{
	namespace
	{
		using Direction = Movement::SPEED_DIRECTION;
		using Limits = Movement::MaxSpeeds;
		constexpr auto walk = Limits::kWalk;
		constexpr auto run = Limits::kRun;
		constexpr auto pi = std::numbers::pi_v<float>;

		float Normalize(float a_speed, const float (&a_limits)[2], float a_fallback)
		{
			if (a_speed <= a_limits[walk]) {
				return a_limits[walk] > 0.0f ? a_speed / a_limits[walk] : a_fallback;
			}
			if (a_speed < a_limits[run]) {
				return 1.0f + (a_speed - a_limits[walk]) / (a_limits[run] - a_limits[walk]);
			}
			return a_limits[run] > 0.0f ? 1.0f + a_speed / a_limits[run] : a_fallback;
		}

		float Denormalize(float a_speed, const float (&a_limits)[2])
		{
			if (a_speed <= 1.0f) {
				return a_speed * a_limits[walk];
			}
			if (a_speed > 2.0f) {
				return (a_speed - 1.0f) * a_limits[run];
			}
			return (2.0f - a_speed) * a_limits[walk] + (a_speed - 1.0f) * a_limits[run];
		}
	}

	void ComputeRotationFromEulerAngles(float a_z, float a_x, float a_y, NiMatrix3& a_rotation)
	{
		a_rotation.EulerAnglesToAxesZXY(a_x, a_y, a_z);
	}

	void ComputeDirectionFromEulerAngles(const NiPoint3& a_angles, NiPoint3& a_direction)
	{
		const auto cosPitch = std::cos(a_angles.x);
		a_direction = NiPoint3{ std::sin(a_angles.z) * cosPitch, std::cos(a_angles.z) * cosPitch, -std::sin(a_angles.x) };
	}

	void ComputeDirectionVector(const NiPoint3& a_angles, const NiPoint3& a_movementRotation, NiPoint3& a_direction, bool a_headingOnly)
	{
		if (a_angles.x == 0.0f && a_angles.y == 0.0f && a_movementRotation.x == 0.0f && a_movementRotation.y == 0.0f) {
			const auto heading = a_angles.z + a_movementRotation.z;
			a_direction = NiPoint3{ std::sin(heading), std::cos(heading), 0.0f };
			return;
		}

		NiMatrix3 actor;
		ComputeRotationFromEulerAngles(a_angles.z, a_headingOnly ? 0.0f : a_angles.x, a_headingOnly ? 0.0f : a_angles.y, actor);
		NiPoint3 movement;
		ComputeDirectionFromEulerAngles(a_movementRotation, movement);
		a_direction = actor * movement;
	}

	float ComputeHeadingFromVector(const NiPoint3& a_direction)
	{
		return std::atan2(a_direction.x, a_direction.y);
	}

	float ComputePitchFromVector(const NiPoint3& a_direction)
	{
		const auto horizontal = std::sqrt(a_direction.x * a_direction.x + a_direction.y * a_direction.y);
		return std::atan2(a_direction.z, horizontal);
	}

	float ComputeAngleBetweenVectors(const NiPoint3& a_unitFrom, const NiPoint3& a_unitTo)
	{
		return std::acos(std::clamp(a_unitFrom.Dot(a_unitTo), -1.0f, 1.0f));
	}

	float ComputeRotationFromDelta(float a_deltaAngle, float a_deltaTime)
	{
		if (a_deltaTime <= 0.0f) {
			return 0.0f;
		}

		// SE 10FA260 preserves both signs at exactly half a turn.
		if (std::abs(a_deltaAngle) > pi) {
			const auto remainder = std::fmod(a_deltaAngle + pi, 2.0f * pi);
			// At a negative whole turn fmod can produce -0. SE 10FA2B5 uses the original sign.
			a_deltaAngle = a_deltaAngle < 0.0f ? remainder + pi : remainder - pi;
		}
		return a_deltaAngle / a_deltaTime;
	}

	float ComputeRotationFromDelta(float a_currentAngle, float a_targetAngle, float a_deltaTime)
	{
		return ComputeRotationFromDelta(a_targetAngle - a_currentAngle, a_deltaTime);
	}

	float ComputeCurrentSpeedForNormalizedDirection(NiPoint3 a_direction, const Limits& a_limits)
	{
		float walkSpeed;
		float runSpeed;
		return ComputeCurrentSpeedForNormalizedDirection(a_direction, a_limits, walkSpeed, runSpeed);
	}

	float ComputeCurrentSpeedForNormalizedDirection(NiPoint3 a_direction, const Limits& a_limits, float& a_walk, float& a_run)
	{
		// SE 10FA6A0 uses the 3D length for gait and only X/Y for directional weights.
		const float length = a_direction.Length();
		if (!(length > 0.0f)) {
			a_walk = a_limits.speeds[Direction::kForward][walk];
			a_run = a_limits.speeds[Direction::kForward][run];
			return 0.0f;
		}

		const auto  inverseLength = 1.0f / length;
		const auto  x = std::abs(a_direction.x * inverseLength);
		const auto  y = std::abs(a_direction.y * inverseLength);
		const auto  scale = 1.0f / (x + y);
		const auto& lateral = a_limits.speeds[a_direction.x >= 0.0f ? Direction::kRight : Direction::kLeft];
		const auto& longitudinal = a_limits.speeds[a_direction.y < 0.0f ? Direction::kBack : Direction::kForward];
		// SE 10FA788 blends each axis before applying the directional weights. The
		// return value is independent of the two outputs even when they share storage.
		const auto runWeight = std::clamp(length - 1.0f, 0.0f, 1.0f);
		const auto walkWeight = length <= 1.0f ? length : 1.0f - runWeight;
		const auto lateralSpeed = lateral[walk] * walkWeight + lateral[run] * runWeight;
		const auto forwardSpeed = longitudinal[walk] * walkWeight + longitudinal[run] * runWeight;
		const auto speed = (forwardSpeed * y + lateralSpeed * x) * scale;
		a_walk = (lateral[walk] * x + longitudinal[walk] * y) * scale;
		a_run = (lateral[run] * x + longitudinal[run] * y) * scale;
		return speed;
	}

	float ComputeCurrentSpeedForDirection(NiPoint3 a_velocity, const Limits& a_limits)
	{
		const auto speed = a_velocity.Length();
		if (speed <= 1.0e-6f) {
			return 0.0f;
		}
		return ComputeCurrentSpeedForDirection(a_velocity * (1.0f / speed), speed, a_limits);
	}

	float ComputeCurrentSpeedForDirection(const NiPoint3& a_direction, float a_speed, const Limits& a_limits)
	{
		const auto x = std::abs(a_direction.x);
		const auto y = std::abs(a_direction.y);
		if (x + y == 0.0f) {
			return 0.0f;
		}

		const auto lateral = a_direction.x >= 0.0f ? Direction::kRight : Direction::kLeft;
		const auto longitudinal = a_direction.y < 0.0f ? Direction::kBack : Direction::kForward;
		const auto speedX = std::min(x * a_speed, a_limits.speeds[lateral][run]);
		const auto speedY = std::min(y * a_speed, a_limits.speeds[longitudinal][run]);
		return (speedX + speedY) / (x + y);
	}

	bool CanStrafe(const Limits& a_limits)
	{
		const auto& left = a_limits.speeds[Direction::kLeft];
		const auto& right = a_limits.speeds[Direction::kRight];
#ifdef SKYRIM_SUPPORT_AE
		return left[walk] > 0.0f && left[run] > 0.0f && right[walk] > 0.0f && right[run] > 0.0f;
#else
		// SE 0x10FAA20 rejects ordered nonpositive limits. An unordered comparison falls through.
		return !(left[walk] <= 0.0f || left[run] <= 0.0f || right[walk] <= 0.0f || right[run] <= 0.0f);
#endif
	}

	float NormalizeSpeed(float a_speed, const Limits& a_limits)
	{
		return Normalize(a_speed, a_limits.speeds[Direction::kForward], 1.0f);
	}

	float DenormalizeSpeed(float a_speed, const Limits& a_limits)
	{
		return Denormalize(a_speed, a_limits.speeds[Direction::kForward]);
	}

	float NormalizeRotationSpeed(float a_speed, const Limits& a_limits)
	{
		const auto speed = Normalize(std::abs(a_speed), a_limits.speeds[Direction::kRotations], 0.0f);
		return a_speed < 0.0f ? -speed : speed;
	}

	float DenormalizeRotationSpeed(float a_speed, const Limits& a_limits)
	{
		const auto speed = Denormalize(std::abs(a_speed), a_limits.speeds[Direction::kRotations]);
		return a_speed < 0.0f ? -speed : speed;
	}

	float NormalizeAcceleration(float a_acceleration, const Limits& a_limits)
	{
		return a_acceleration / a_limits.speeds[Direction::kForward][run];
	}

	float DenormalizeAcceleration(float a_acceleration, const Limits& a_limits)
	{
		return a_acceleration * a_limits.speeds[Direction::kForward][run];
	}

	float NormalizeRotateWhileMoving(float a_speed, const Limits& a_limits)
	{
		return a_speed * 2.0f / a_limits.rotateWhileMovingRun;
	}

	float DenormalizeRotateWhileMoving(float a_speed, const Limits& a_limits)
	{
		return a_speed * a_limits.rotateWhileMovingRun * 0.5f;
	}

	float NormalizeAngleAcceleration(float a_acceleration, const Limits& a_limits)
	{
		return a_acceleration / a_limits.rotateWhileMovingRun;
	}

	float DenormalizeAngleAcceleration(float a_acceleration, const Limits& a_limits)
	{
		return a_acceleration * a_limits.rotateWhileMovingRun;
	}

	void ComputeTimeAndDistanceToStop(float a_speed, float a_deceleration, float& a_time, float& a_distance)
	{
		EstimateTransitionDistance(a_speed, 0.0f, a_deceleration, a_deceleration, a_distance, a_time);
	}

	void EstimateTransitionDistance(float a_speed, float a_targetSpeed, float a_acceleration, float a_deceleration, float& a_distance, float& a_time)
	{
		const float change = a_targetSpeed - a_speed;
		const float rate = change < 0.0f ? a_deceleration : a_acceleration;
		if (rate <= 0.0f) {
			a_time = std::numeric_limits<float>::max();
			a_distance = a_time;
			return;
		}

		a_time = std::abs(change) / rate;
		a_distance = (a_speed + change * 0.5f) * a_time;
	}
}
