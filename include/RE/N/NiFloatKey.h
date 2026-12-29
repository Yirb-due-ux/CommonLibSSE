#pragma once

#include "RE/N/NiAnimationKey.h"

namespace RE
{
	class NiFloatKey : public NiAnimationKey
	{
	public:
		NiFloatKey();
		NiFloatKey(float a_time, float a_value);
		~NiFloatKey();

		[[nodiscard]] float GetValue() const;
		void                SetValue(float a_value);
		NiFloatKey*         GetKeyAt(std::uint32_t a_index, std::uint8_t a_keySize);

	protected:
		float _value;  // 04
	};
	static_assert(sizeof(NiFloatKey) == 0x8);

#ifndef SKYRIM_SUPPORT_AE
	class NiLinFloatKey : public NiFloatKey
	{};
	static_assert(sizeof(NiLinFloatKey) == 0x08);

	// SE CF84C0 uses the previous key's outgoing and the next key's incoming tangent.
	class NiBezFloatKey : public NiFloatKey
	{
	public:
		float inTangent;   // 08
		float outTangent;  // 0C
	};
	static_assert(offsetof(NiBezFloatKey, inTangent) == 0x08);
	static_assert(offsetof(NiBezFloatKey, outTangent) == 0x0C);
	static_assert(sizeof(NiBezFloatKey) == 0x10);

	// SE CFE950 computes both tangents from tension, continuity and bias.
	class NiTCBFloatKey : public NiFloatKey
	{
	public:
		float tension;     // 08
		float continuity;  // 0C
		float bias;        // 10
		float inTangent;   // 14
		float outTangent;  // 18
	};
	static_assert(offsetof(NiTCBFloatKey, tension) == 0x08);
	static_assert(offsetof(NiTCBFloatKey, inTangent) == 0x14);
	static_assert(offsetof(NiTCBFloatKey, outTangent) == 0x18);
	static_assert(sizeof(NiTCBFloatKey) == 0x1C);
#endif
}
