#pragma once

#include "RE/M/Movement.h"

// Movement math adapted from fenix31415 fbd9a0c3 for the SE movement controller.
namespace RE
{
	class NiMatrix3;
	class NiPoint3;

	namespace MovementUtils
	{
		// Angles are radians. The forward direction is the second column of Z * X * Y.
		void  ComputeRotationFromEulerAngles(float a_z, float a_x, float a_y, NiMatrix3& a_rotation);
		void  ComputeDirectionFromEulerAngles(const NiPoint3& a_angles, NiPoint3& a_direction);
		void  ComputeDirectionVector(const NiPoint3& a_angles, const NiPoint3& a_movementRotation, NiPoint3& a_direction, bool a_headingOnly);
		float ComputeHeadingFromVector(const NiPoint3& a_direction);
		float ComputePitchFromVector(const NiPoint3& a_direction);
		float ComputeAngleBetweenVectors(const NiPoint3& a_unitFrom, const NiPoint3& a_unitTo);
		float ComputeRotationFromDelta(float a_deltaAngle, float a_deltaTime);
		float ComputeRotationFromDelta(float a_currentAngle, float a_targetAngle, float a_deltaTime);

		// Normalized length 1 means walk, 2 means run. A nonzero direction must have an XY component.
		float ComputeCurrentSpeedForNormalizedDirection(NiPoint3 a_direction, const Movement::MaxSpeeds& a_limits);
		float ComputeCurrentSpeedForNormalizedDirection(NiPoint3 a_direction, const Movement::MaxSpeeds& a_limits, float& a_walk, float& a_run);
		float ComputeCurrentSpeedForDirection(NiPoint3 a_velocity, const Movement::MaxSpeeds& a_limits);
		float ComputeCurrentSpeedForDirection(const NiPoint3& a_direction, float a_speed, const Movement::MaxSpeeds& a_limits);
		bool  CanStrafe(const Movement::MaxSpeeds& a_limits);

		float NormalizeSpeed(float a_speed, const Movement::MaxSpeeds& a_limits);
		float DenormalizeSpeed(float a_speed, const Movement::MaxSpeeds& a_limits);
		float NormalizeRotationSpeed(float a_speed, const Movement::MaxSpeeds& a_limits);
		float DenormalizeRotationSpeed(float a_speed, const Movement::MaxSpeeds& a_limits);

		// For normalization, supply nonzero forward run and moving rotation limits.
		float NormalizeAcceleration(float a_acceleration, const Movement::MaxSpeeds& a_limits);
		float DenormalizeAcceleration(float a_acceleration, const Movement::MaxSpeeds& a_limits);
		float NormalizeRotateWhileMoving(float a_speed, const Movement::MaxSpeeds& a_limits);
		float DenormalizeRotateWhileMoving(float a_speed, const Movement::MaxSpeeds& a_limits);
		float NormalizeAngleAcceleration(float a_acceleration, const Movement::MaxSpeeds& a_limits);
		float DenormalizeAngleAcceleration(float a_acceleration, const Movement::MaxSpeeds& a_limits);

		// Output order follows the engine. Nonpositive acceleration gives FLT_MAX for both results.
		void ComputeTimeAndDistanceToStop(float a_speed, float a_deceleration, float& a_time, float& a_distance);
		void EstimateTransitionDistance(float a_speed, float a_targetSpeed, float a_acceleration, float a_deceleration, float& a_distance, float& a_time);
	}
}
