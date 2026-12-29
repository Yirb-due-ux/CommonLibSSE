#pragma once

#include "RE/I/IMovementInterface.h"
#ifndef SKYRIM_SUPPORT_AE
#	include "RE/B/BSTSmartPointer.h"
#	include "RE/H/hkpCharacterState.h"
#	include "RE/I/IMovementParameters.h"
#endif

namespace RE
{
	class NiPoint3;
	struct BSPathingLocation;
	namespace Movement
	{
		struct MaxSpeeds;
		struct Thresholds;
	}

	class IMovementState : public IMovementInterface
	{
	public:
		inline static constexpr auto RTTI = RTTI_IMovementState;
		inline static constexpr auto VTABLE = VTABLE_IMovementState;

		~IMovementState() override;  // 00

		// add
#ifndef SKYRIM_SUPPORT_AE
		virtual std::uint32_t DoGetNumericID() = 0;  // 01 - SE 60EA70
		// The actor replaces a live location. The null state leaves it unchanged.
		virtual void DoGetPathingLocation(BSPathingLocation& a_location) = 0;  // 02 - SE 60EA80
		virtual void DoGetLocation(NiPoint3& a_position) = 0;                  // 03 - SE 60EAD0
		virtual void DoGetEulerAngles(NiPoint3& a_angles) = 0;                 // 04 - SE 60EAF0
#else
		virtual void Unk_01(void) = 0;  // 01
		virtual void Unk_02(void) = 0;  // 02
		virtual void Unk_03(void) = 0;  // 03
		virtual void Unk_04(void) = 0;  // 04
#endif
		virtual float DoGetMovementSpeed() = 0;  // 05
		virtual float DoGetRotationSpeed() = 0;  // 06
#ifndef SKYRIM_SUPPORT_AE
		// Initialize rotation before dispatch. The null state (SE 10C4240) leaves it untouched.
		virtual void DoGetMovementRotation(NiPoint3& a_rotation) = 0;  // 07 - SE 60EB20
		// Use the speed limits only on success (SE 10C3A8C).
		virtual bool  DoGetCurrentMaxSpeeds(Movement::MaxSpeeds& a_speeds) = 0;  // 08 - SE 60EB80
		virtual float DoGetMovementRadius() = 0;                                 // 09 - SE 60ECE0
		virtual float DoGetMovementWidth() = 0;                                  // 0A - SE 60ED30
		virtual float DoGetMovementLength() = 0;                                 // 0B - SE 60ED80
		virtual float DoGetMovementHeight() = 0;                                 // 0C - SE 60EBD0
		virtual float DoGetLookingHeight() = 0;                                  // 0D - SE 60EBF0
		// Require both success and a non-null output. The null state leaves the old pointer intact.
		virtual bool DoMakeDefaultMovementParameters(BSTSmartPointer<IMovementParameters>& a_out) = 0;  // 0E - SE 60EC20
		// Borrowed static object. Never adopt it into a smart pointer.
		virtual const IMovementParameters& DoGetDefaultMovementParameters() = 0;  // 0F - SE 60ECD0
		// Failure preserves all three values. Start with fresh thresholds for default behavior.
		virtual bool DoGetMovementThresholds(Movement::Thresholds& a_thresholds) = 0;  // 10 - SE 60EDD0
		// A missing controller also returns zero (kOnGround).
		virtual hkpCharacterStateType DoGetCharacterState() = 0;        // 11 - SE 60EE00
		virtual bool                  IsRiddenByPlayer() = 0;           // 12 - SE 60EE40
		virtual bool                  DoGetUseVelocityObstacles() = 0;  // 13 - SE 60EEC0
#else
		virtual void Unk_07(void) = 0;                                 // 07
		virtual void Unk_08(void) = 0;                                 // 08
		virtual void DoGetMovementRotation(NiPoint3& a_rotation) = 0;  // 09
		virtual void Unk_0A(void) = 0;                                 // 0A
		virtual void Unk_0B(void) = 0;                                 // 0B
		virtual void Unk_0C(void) = 0;                                 // 0C
		virtual void Unk_0D(void) = 0;                                 // 0D
		virtual void Unk_0E(void) = 0;                                 // 0E
		virtual void Unk_0F(void) = 0;                                 // 0F
		virtual void Unk_10(void) = 0;                                 // 10
		virtual void Unk_11(void) = 0;                                 // 11
		virtual void Unk_12(void) = 0;                                 // 12
		virtual void Unk_13(void) = 0;                                 // 13
#endif
	};
	static_assert(sizeof(IMovementState) == 0x8);
}
