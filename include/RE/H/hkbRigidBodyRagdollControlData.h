#pragma once

#ifndef SKYRIM_SUPPORT_AE

// Gains and recovery limits for keyframed ragdoll bones.
namespace RE
{
	// SE 1.5.97 D4670 registers members at 17465C0.
	struct hkaKeyFrameHierarchyUtilityControlData
	{
		float hierarchyGain;               // 00
		float velocityDamping;             // 04
		float accelerationGain;            // 08
		float velocityGain;                // 0C
		float positionGain;                // 10
		float positionMaxLinearVelocity;   // 14
		float positionMaxAngularVelocity;  // 18
		float snapGain;                    // 1C
		float snapMaxLinearVelocity;       // 20
		float snapMaxAngularVelocity;      // 24
		float snapMaxLinearDistance;       // 28
		float snapMaxAngularDistance;      // 2C
	};
	static_assert(offsetof(hkaKeyFrameHierarchyUtilityControlData, hierarchyGain) == 0x00);
	static_assert(offsetof(hkaKeyFrameHierarchyUtilityControlData, velocityDamping) == 0x04);
	static_assert(offsetof(hkaKeyFrameHierarchyUtilityControlData, accelerationGain) == 0x08);
	static_assert(offsetof(hkaKeyFrameHierarchyUtilityControlData, velocityGain) == 0x0C);
	static_assert(offsetof(hkaKeyFrameHierarchyUtilityControlData, positionGain) == 0x10);
	static_assert(offsetof(hkaKeyFrameHierarchyUtilityControlData, positionMaxLinearVelocity) == 0x14);
	static_assert(offsetof(hkaKeyFrameHierarchyUtilityControlData, positionMaxAngularVelocity) == 0x18);
	static_assert(offsetof(hkaKeyFrameHierarchyUtilityControlData, snapGain) == 0x1C);
	static_assert(offsetof(hkaKeyFrameHierarchyUtilityControlData, snapMaxLinearVelocity) == 0x20);
	static_assert(offsetof(hkaKeyFrameHierarchyUtilityControlData, snapMaxAngularVelocity) == 0x24);
	static_assert(offsetof(hkaKeyFrameHierarchyUtilityControlData, snapMaxLinearDistance) == 0x28);
	static_assert(offsetof(hkaKeyFrameHierarchyUtilityControlData, snapMaxAngularDistance) == 0x2C);
	static_assert(sizeof(hkaKeyFrameHierarchyUtilityControlData) == 0x30);

	// SE 1.5.97 C7A60 registers members at 170A490.
	struct hkbRigidBodyRagdollControlData
	{
		alignas(16) hkaKeyFrameHierarchyUtilityControlData keyFrameHierarchyControlData;  // 00
		float        durationToBlend;                                                     // 30
		std::uint8_t pad34[12];                                                           // 34
	};
	static_assert(offsetof(hkbRigidBodyRagdollControlData, keyFrameHierarchyControlData) == 0x00);
	static_assert(offsetof(hkbRigidBodyRagdollControlData, durationToBlend) == 0x30);
	static_assert(alignof(hkbRigidBodyRagdollControlData) == 0x10);
	static_assert(sizeof(hkbRigidBodyRagdollControlData) == 0x40);
}
#endif
