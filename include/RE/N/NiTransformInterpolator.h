#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/N/NiKeyBasedInterpolator.h"
#	include "RE/N/NiQuatTransform.h"
#	include "RE/N/NiTransformData.h"

// SE CD2C40 caches the sampled transform and one index per animation channel.
namespace RE
{
	class NiTransformInterpolator : public NiKeyBasedInterpolator
	{
	public:
		inline static constexpr auto RTTI = RTTI_NiTransformInterpolator;
		inline static constexpr auto Ni_RTTI = NiRTTI_NiTransformInterpolator;
		inline static constexpr auto VTABLE = VTABLE_NiTransformInterpolator;

		NiTransformInterpolator(const NiTransformInterpolator&) = delete;
		NiTransformInterpolator& operator=(const NiTransformInterpolator&) = delete;
		~NiTransformInterpolator() override;  // 00

		const NiRTTI* GetRTTI() const override;                                                               // 02
		bool          Update1(float a_time, NiObjectNET* a_interpTarget, NiQuatTransform& a_value) override;  // 25
		bool          IsTransformValueSupported() const override;                                             // 30
		void          GetActiveTimeRange(float& a_start, float& a_end) const override;                        // 32

		// SE CD2F10 maps channel 0 to position, 1 to rotation and 2 to scale.
		std::uint16_t GetKeyChannelCount() const override;                      // 39
		std::uint32_t GetKeyCount(std::uint16_t a_channel) const override;      // 3A
		KeyType       GetKeyType(std::uint16_t a_channel) const override;       // 3B
		KeyContent    GetKeyContent(std::uint16_t a_channel) const override;    // 3C
		void*         GetKeyArray(std::uint16_t a_channel) const override;      // 3D
		std::uint8_t  GetKeyStride(std::uint16_t a_channel) const override;     // 3E
		bool          GetChannelPosed(std::uint16_t a_channel) const override;  // 3F

		NiQuatTransform            val;          // 18
		NiPointer<NiTransformData> data;         // 38
		std::uint16_t              curPosInd;    // 40
		std::uint16_t              curRotInd;    // 42
		std::uint16_t              curScaleInd;  // 44
		bool                       useValue;     // 46
		std::uint8_t               pad47;        // 47
	};
	static_assert(offsetof(NiTransformInterpolator, val) == 0x18);
	static_assert(offsetof(NiTransformInterpolator, data) == 0x38);
	static_assert(offsetof(NiTransformInterpolator, curPosInd) == 0x40);
	static_assert(offsetof(NiTransformInterpolator, curRotInd) == 0x42);
	static_assert(offsetof(NiTransformInterpolator, curScaleInd) == 0x44);
	static_assert(offsetof(NiTransformInterpolator, useValue) == 0x46);
	static_assert(sizeof(NiTransformInterpolator) == 0x48);
}
#endif
