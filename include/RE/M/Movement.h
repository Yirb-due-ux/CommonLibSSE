#pragma once

#include "RE/B/BSFixedString.h"

namespace RE
{
	namespace Movement
	{
		struct SPEED_DIRECTIONS
		{
			enum SPEED_DIRECTION : std::uint32_t
			{
				kLeft,
				kRight,
				kForward,
				kBack,
				kRotations,

				kTotal
			};
		};
		using SPEED_DIRECTION = SPEED_DIRECTIONS::SPEED_DIRECTION;

		struct MaxSpeeds
		{
		public:
			enum
			{
				kWalk,
				kRun,

				kTotal
			};

			// members
			float speeds[SPEED_DIRECTIONS::kTotal][kTotal];  // 00
			float rotateWhileMovingRun;                      // 28
		};
		static_assert(sizeof(MaxSpeeds) == 0x2C);

#ifndef SKYRIM_SUPPORT_AE
		// Native callers initialize all three thresholds to FLT_MAX before dispatch.
		struct Thresholds
		{
			float directionAngle{ FLT_MAX };   // 00 - radians
			float speedDifference{ FLT_MAX };  // 04
			float unk08{ FLT_MAX };            // 08 - only the sentinel check is confirmed
		};
		static_assert(sizeof(Thresholds) == 0x0C);
#endif

		struct TypeData
		{
		public:
			// members
			BSFixedString typeName;       // 00 - MNAM
			MaxSpeeds     defaultData;    // 08 - SPED
			float         directional;    // 34 - INAM~
			float         movementSpeed;  // 38
			float         rotationSpeed;  // 3C - ~INAM
		};
		static_assert(sizeof(TypeData) == 0x40);
	}
}
