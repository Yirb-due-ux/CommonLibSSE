#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/N/NiFloatKey.h"
#	include "RE/N/NiQuaternion.h"

// Rotation key layouts for quaternion tracks and independent Euler axis tracks.
namespace RE
{
	class NiRotKey : public NiAnimationKey
	{
	public:
		NiQuaternion val;  // 04
	};
	static_assert(offsetof(NiRotKey, val) == 0x04);
	static_assert(sizeof(NiRotKey) == 0x14);

	class NiLinRotKey : public NiRotKey
	{};
	static_assert(sizeof(NiLinRotKey) == 0x14);

	// SE CF9B70 reads a control quaternion from each endpoint.
	class NiBezRotKey : public NiRotKey
	{
	public:
		NiQuaternion control;  // 14
	};
	static_assert(offsetof(NiBezRotKey, control) == 0x14);
	static_assert(sizeof(NiBezRotKey) == 0x24);

	// SE D005A0 uses +20 on the left key and +30 on the right key.
	class NiTCBRotKey : public NiRotKey
	{
	public:
		float        tension;     // 14
		float        continuity;  // 18
		float        bias;        // 1C
		NiQuaternion outControl;  // 20
		NiQuaternion inControl;   // 30
	};
	static_assert(offsetof(NiTCBRotKey, tension) == 0x14);
	static_assert(offsetof(NiTCBRotKey, outControl) == 0x20);
	static_assert(offsetof(NiTCBRotKey, inControl) == 0x30);
	static_assert(sizeof(NiTCBRotKey) == 0x40);

	// SE CD34CD and CDC0C0 read three independent float arrays from one rotation key.
	class NiEulerRotKey : public NiRotKey
	{
	public:
		std::uint32_t numKeys[3];      // 14
		KeyType       types[3];        // 20
		std::uint8_t  keySizes[3];     // 2C
		std::uint8_t  pad2F;           // 2F
		NiFloatKey*   keys[3];         // 30
		std::uint32_t lastIndices[3];  // 48
		std::uint32_t pad54;           // 54
	};
	static_assert(offsetof(NiEulerRotKey, numKeys) == 0x14);
	static_assert(offsetof(NiEulerRotKey, types) == 0x20);
	static_assert(offsetof(NiEulerRotKey, keySizes) == 0x2C);
	static_assert(offsetof(NiEulerRotKey, keys) == 0x30);
	static_assert(offsetof(NiEulerRotKey, lastIndices) == 0x48);
	static_assert(sizeof(NiEulerRotKey) == 0x58);
}
#endif
