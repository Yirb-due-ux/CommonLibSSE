#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/N/NiPoint3.h"
#	include "RE/N/NiQuaternion.h"

// A transform interpolator can supply any subset of translation, rotation and scale.
namespace RE
{
	class NiQuatTransform
	{
	public:
		// SE CD2E1C tests scale, rotation.x and translation.x against -FLT_MAX.
		static constexpr float kInvalid = -(std::numeric_limits<float>::max)();

		[[nodiscard]] bool IsInvalidTranslation() const noexcept { return translation.x == kInvalid; }
		[[nodiscard]] bool IsInvalidRotation() const noexcept { return rotation.x == kInvalid; }
		[[nodiscard]] bool IsInvalidScale() const noexcept { return scale == kInvalid; }
		[[nodiscard]] bool IsInvalid() const noexcept { return IsInvalidTranslation() && IsInvalidRotation() && IsInvalidScale(); }

		NiPoint3     translation{ kInvalid, kInvalid, kInvalid };         // 00
		NiQuaternion rotation{ kInvalid, kInvalid, kInvalid, kInvalid };  // 0C
		float        scale{ kInvalid };                                   // 1C
	};
	static_assert(offsetof(NiQuatTransform, translation) == 0);
	static_assert(offsetof(NiQuatTransform, rotation) == 0x0C);
	static_assert(offsetof(NiQuatTransform, scale) == 0x1C);
	static_assert(sizeof(NiQuatTransform) == 0x20);
}
#endif
