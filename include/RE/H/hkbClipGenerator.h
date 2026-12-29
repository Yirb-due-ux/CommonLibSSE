#pragma once

#include "RE/H/hkQsTransform.h"
#include "RE/H/hkaDefaultAnimationControl.h"
#include "RE/H/hkbContext.h"
#include "RE/H/hkbEventProperty.h"
#include "RE/H/hkbGenerator.h"

namespace RE
{
	class hkClipTrigger
	{
	public:
		float            localTime;            // 00
		hkbEventProperty event;                // 08
		bool             relativeToEndOfClip;  // 18
		bool             acyclic;              // 19
		bool             isAnnotation;         // 1A
	};
	static_assert(sizeof(hkClipTrigger) == 0x20);

	class hkbClipTriggerArray : public hkReferencedObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbClipTriggerArray;
		inline static constexpr auto VTABLE = VTABLE_hkbClipTriggerArray;

		~hkbClipTriggerArray() override;  // 00

		// members
		hkArray<hkClipTrigger> triggers;  // 10
	};
	static_assert(sizeof(hkbClipTriggerArray) == 0x20);

	class hkbClipGenerator : public hkbGenerator
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbClipGenerator;
		inline static constexpr auto VTABLE = VTABLE_hkbClipGenerator;

#ifndef SKYRIM_SUPPORT_AE
		// SE A0BB10 frees 0xE0 bytes per capacity unit. The element layout is unknown.
		// Keep the array header readable without allowing hkRefVariant pointer arithmetic.
		struct AnimData;

		// SE 17080F0. Keep flags byte-compatible with existing callers.
		enum Flag : std::uint8_t
		{
			kContinueMotionAtEnd = 1 << 0,
			kSyncHalfCycleInPingPongMode = 1 << 1,
			kMirror = 1 << 2,
			kForceDensePose = 1 << 3,
			kDontConvertAnnotationsToTriggers = 1 << 4,
			kIgnoreMotion = 1 << 5
		};

		// SE A0D586 allocates a 16-byte record. A0C51B advances its weight.
		struct alignas(16) Echo
		{
			float offsetLocalTime;
			float weight;
			float dwdt;  // Change in weight per second.
		};
		static_assert(offsetof(Echo, offsetLocalTime) == 0);
		static_assert(offsetof(Echo, weight) == 4);
		static_assert(offsetof(Echo, dwdt) == 8);
		static_assert(alignof(Echo) == 0x10);
		static_assert(sizeof(Echo) == 0x10);
#endif

		enum PlaybackMode
		{
			kModeSinglePlay = 0,
			kModeLooping = 1,
			kModeUserControlled = 2,
			kModePingPong = 3,
			kModeCount = 4
		};

		~hkbClipGenerator() override;  // 00

		// override (hkbNode)
		void Activate(const hkbContext& a_context) override;                  // 04
		void Update(const hkbContext& a_context, float a_timestep) override;  // 05
		void Deactivate(const hkbContext& a_context) override;                // 07

		// override (hkbGenerator)
		void Generate(
			const hkbContext&          a_context,
			const hkbGeneratorOutput** a_activeChildrenOutput,
			hkbGeneratorOutput&        a_output,
			float                      a_timeOffset = 0.0f) const override;          // 17
		void UpdateSync(const hkbContext& a_context, hkbNodeInfo& a_info) override;  // 19
		void SetLocalTime(float a_time) override;                                    // 1A
		void StartEcho(float a_duration) override;                                   // 1B

#ifndef SKYRIM_SUPPORT_AE
		// SE A0D770 uses the control's binding and crop amounts. Before activation
		// the native function has no valid input. Treat that case as zero duration.
		[[nodiscard]] float GetDurationLocalTime() const noexcept
		{
			const auto* control = animationControl.get();
			if (!control) {
				return 0.0f;
			}

			const auto* activeBinding = control->binding;
			const auto* animation = activeBinding ? activeBinding->animation.get() : nullptr;
			const float duration = animation ? animation->duration : 0.01333f;  // SE 171DA84
			const float cropped = duration - (control->cropEndAmountLocalTime + control->cropStartAmountLocalTime);
			return cropped > 0.0f ? cropped : 0.0f;
		}

		// SE A0E680 converts enforced playback seconds into a local clip offset.
		[[nodiscard]] float GetLocalStartOffset() const noexcept
		{
			if (!animationControl) {
				return 0.0f;
			}
			const float duration = GetDurationLocalTime();
			const float offset = enforcedDuration > 0.0f ? (startTime / enforcedDuration) * duration : startTime;
			return offset < duration ? offset : duration;
		}
#endif

		// members
		hkStringPtr                   animationName;               // 048
		hkRefPtr<hkbClipTriggerArray> triggers;                    // 050
		float                         cropStartAmountLocalTime;    // 058
		float                         cropEndAmountLocalTime;      // 05C
		float                         startTime;                   // 060
		float                         playbackSpeed;               // 064
		float                         enforcedDuration;            // 068
		float                         userControlledTimeFraction;  // 06C
#ifndef SKYRIM_SUPPORT_AE
		std::int16_t animationBindingIndex;  // 070 - SE A0BC66 treats -1 as unbound.
#else
		std::uint16_t animationBindingIndex;  // 070
#endif
		REX::EnumSet<PlaybackMode, uint8_t> mode;   // 072
		std::uint8_t                        flags;  // 073
		std::uint32_t                       unk74;  // 074
#ifndef SKYRIM_SUPPORT_AE
		hkArray<AnimData> animDatas;  // 078
#else
		hkArray<hkRefVariant> animDatas;  // 078
#endif
		hkRefPtr<hkaDefaultAnimationControl>  animationControl;   // 088
		hkRefPtr<hkbClipTriggerArray>         originalTriggers;   // 090
		hkaDefaultAnimationControlMapperData* mapperData;         // 098
		hkaAnimationBinding*                  binding;            // 0A0
		hkRefVariant                          mirroredAnimation;  // 0A8
		hkQsTransform                         extractedMotion;    // 0B0
#ifndef SKYRIM_SUPPORT_AE
		hkArray<Echo> echos;  // 0E0
#else
		hkArray<hkRefVariant> echos;  // 0E0
#endif
		float        localTime;                           // 0F0
		float        time;                                // 0F4
		float        previousUserControlledTimeFraction;  // 0F8
		std::int32_t bufferSize;                          // 0FC
		std::int32_t echoBufferSize;                      // 100
		bool         atEnd;                               // 104
		bool         ignoreStartTime;                     // 105
		bool         pingPongBackward;                    // 106
		std::uint8_t pad107[9];                           // 107
	};
	static_assert(offsetof(hkbClipGenerator, startTime) == 0x60);
	static_assert(offsetof(hkbClipGenerator, enforcedDuration) == 0x68);
	static_assert(offsetof(hkbClipGenerator, animationControl) == 0x88);
	static_assert(offsetof(hkbClipGenerator, mapperData) == 0x98);
	static_assert(offsetof(hkbClipGenerator, animationBindingIndex) == 0x70);
	static_assert(offsetof(hkbClipGenerator, flags) == 0x73);
	static_assert(offsetof(hkbClipGenerator, animDatas) == 0x78);
	static_assert(offsetof(hkbClipGenerator, echos) == 0xE0);
	static_assert(sizeof(hkbClipGenerator) == 0x110);
}
