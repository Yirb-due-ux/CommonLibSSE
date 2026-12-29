#pragma once

#ifndef SKYRIM_SUPPORT_AE

// Force limit and recovery gains used by powered ragdoll constraints.
namespace RE
{
	// SE 1.5.97 C7270 registers members at 1702570.
	struct hkbPoweredRagdollControlData
	{
		alignas(16) float maxForce;                 // 00
		float        tau;                           // 04
		float        damping;                       // 08
		float        proportionalRecoveryVelocity;  // 0C
		float        constantRecoveryVelocity;      // 10
		std::uint8_t pad14[12];                     // 14
	};
	static_assert(offsetof(hkbPoweredRagdollControlData, maxForce) == 0x00);
	static_assert(offsetof(hkbPoweredRagdollControlData, tau) == 0x04);
	static_assert(offsetof(hkbPoweredRagdollControlData, damping) == 0x08);
	static_assert(offsetof(hkbPoweredRagdollControlData, proportionalRecoveryVelocity) == 0x0C);
	static_assert(offsetof(hkbPoweredRagdollControlData, constantRecoveryVelocity) == 0x10);
	static_assert(alignof(hkbPoweredRagdollControlData) == 0x10);
	static_assert(sizeof(hkbPoweredRagdollControlData) == 0x20);
}
#endif
