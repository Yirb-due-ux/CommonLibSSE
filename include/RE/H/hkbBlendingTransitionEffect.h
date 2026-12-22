#pragma once

#include "RE/H/hkArray.h"
#include "RE/H/hkQsTransform.h"
#include "RE/H/hkbBlendCurveUtils.h"
#include "RE/H/hkbTransitionEffect.h"
#include "REL/Relocation.h"

namespace RE
{
	class hkbBehaviorGraph;
	class hkbGeneratorSyncInfo;

	class hkbBlendingTransitionEffectInternalState : public hkReferencedObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbBlendingTransitionEffectInternalState;
		inline static constexpr auto VTABLE = VTABLE_hkbBlendingTransitionEffectInternalState;

		~hkbBlendingTransitionEffectInternalState() override;  // 00

		// members
		hkArray<hkQsTransform> characterPoseAtBeginningOfTransition;  // 10
		float                  timeRemaining;                         // 20
		float                  timeInTransition;                      // 24
		bool                   applySelfTransition;                   // 28
		bool                   initializeCharacterPose;               // 29
		std::uint8_t           pad2A[6];                              // 2A
	};
	static_assert(offsetof(hkbBlendingTransitionEffectInternalState, timeRemaining) == 0x20);
	static_assert(sizeof(hkbBlendingTransitionEffectInternalState) == 0x30);

	class hkbBlendingTransitionEffect : public hkbTransitionEffect
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbBlendingTransitionEffect;
		inline static constexpr auto VTABLE = VTABLE_hkbBlendingTransitionEffect;

		enum class FlagBits
		{
			kNone = 0,
			kIgnoreFromWorldFromModel = 1 << 0,  // Use only the to-generator world-from-model.
			kSync = 1 << 1,                      // Synchronize the child generator cycles.
			kIgnoreToWorldFromModel = 1 << 2     // Use only the from-generator world-from-model.
		};
		using Flags = REX::EnumSet<FlagBits, std::uint16_t>;

		// SE 1.5.97 deleting destructor at 0x140A05EB0. When deletion is requested,
		// this bit selects the fixed 0x90-byte free instead of the size in the object.
		enum class DeletingDestructorFlag : std::uint32_t
		{
			kFreeFixedSize = 1 << 2
		};

		// Verified transition-effect slots used for private table dispatch.
		enum class Slot : std::size_t
		{
			kIsDone = 0x1C,
			kIsSyncable = 0x21,
			kToStarted = 0x22,
			kUseFromOnly = 0x23,
			kFromSyncInfo = 0x24,
			kBlendDuration = 0x25,
			kIsFirstFrame = 0x26
		};

#ifndef SKYRIM_SUPPORT_AE
		// A3F9D0 makes a 0x90 native clone. For a derived clone the caller must
		// construct the complete type once and publish its size only afterwards.
		// Handle a null result before returning to the state machine (A1B508).
		// For MSVC 19.44 only flags 0/1 are safe on the compiler-generated slot 0.
		// An SE adapter must mask bit 2 before accepting other deleting calls.
		template <class T>
		[[nodiscard]] T* TryCreateClone() const noexcept
		{
			static_assert(std::is_final_v<T> && std::derived_from<T, hkbBlendingTransitionEffect>);
			static_assert(std::is_nothrow_constructible_v<T, const hkbBlendingTransitionEffect&>);
			// Inherited CloneNode would silently allocate only 0x90 bytes at the next clone.
			static_assert(!std::is_same_v<decltype(&T::CloneNode), decltype(&hkbBlendingTransitionEffect::CloneNode)>);
			static_assert(alignof(T) <= 16 && sizeof(T) < kMemSize);
			auto* block = AllocateClone(sizeof(T));
			if (!block)
				return nullptr;
			auto*                        result = std::construct_at(static_cast<T*>(block), *this);
			hkbBlendingTransitionEffect& effect = *result;
			assert(effect.GetReferenceCount() == 1 && effect.cloneState.get() == CloneState::kClone);
			effect.memSizeAndFlags = static_cast<std::uint16_t>(sizeof(T));
			return result;
		}

		static void* operator new(std::size_t) = delete;
		static void* operator new[](std::size_t) = delete;
		static void  operator delete(void* a_object, std::size_t a_size) noexcept;

		// Raw storage only. Do not call this on a live C++ base subobject.
		static hkbBlendingTransitionEffect* CopyConstruct(void* a_storage, const hkbBlendingTransitionEffect* a_source)
		{
			static REL::Relocation<decltype(&hkbBlendingTransitionEffect::CopyConstruct)> func{ REL::ID(59273) };  // CopyConstruct, SE A3F690
			return func(a_storage, a_source);
		}
#endif

		enum class EndMode
		{
			kNone = 0,
			kTransitionUntilEndOfFromGenerator = 1,
			kCapDurationAtEndOfFromGenerator = 2
		};

#ifndef SKYRIM_SUPPORT_AE
		hkbBlendingTransitionEffect() noexcept;
		hkbBlendingTransitionEffect(const hkbBlendingTransitionEffect& a_source) noexcept;
		hkbBlendingTransitionEffect& operator=(const hkbBlendingTransitionEffect&) = delete;
#endif
		~hkbBlendingTransitionEffect() override;  // 00

		// override (hkReferencedObject)
		const hkClass* GetClassType() const override;  // 01

		// override (hkbNode)
		void Activate(const hkbContext& a_context) override;                  // 04
		void Update(const hkbContext& a_context, float a_timestep) override;  // 05
		void Deactivate(const hkbContext& a_context) override;                // 07

		void                GetChildren(GetChildrenFlags a_flags, ChildrenInfo& a_children) override;  // 09
		hkbNode*            CloneNode(hkbBehaviorGraph& a_graph) const override;                       // 0C
		hkReferencedObject* CreateInternalState() override;                                            // 0D
		void                GetInternalState(hkReferencedObject& a_state) const override;              // 0E
		void                SetInternalState(const hkReferencedObject& a_state) override;              // 10

		// override (hkbGenerator)
		void Generate(
			const hkbContext&          a_context,
			const hkbGeneratorOutput** a_activeChildrenOutput,
			hkbGeneratorOutput&        a_output,
			float                      a_timeOffset = 0.0f) const override;          // 17
		bool CanRecycleOutput(void) const override;                                  // 18
		void UpdateSync(const hkbContext& a_context, hkbNodeInfo& a_info) override;  // 19

		// override (hkbTransitionEffect)
		bool  IsDone(void) override;                                     // 1C
		void  SetFromGenerator(hkbGenerator* a_fromGenerator) override;  // 1D
		void  SetToGenerator(hkbGenerator* a_toGenerator) override;      // 1E
		float GetFromGeneratorBlendOutTime(void) override;               // 1F
		float GetToGeneratorBlendInTime(void) override;                  // 20

		// add
		virtual bool                        IsSyncable(hkbBehaviorGraph& a_behaviorGraph);                // 21
		virtual bool                        HasToGeneratorBeenActivatedInThisFrame(void) const;           // 22
		virtual bool                        UseFromGeneratorToSyncOnly(void) const;                       // 23
		virtual const hkbGeneratorSyncInfo& GetFromGeneratorSyncInfo(hkbBehaviorGraph& a_behaviorGraph);  // 24
		virtual float                       GetTransitionDuration(void) const;                            // 25
		virtual bool                        IsFirstFrame(void) const;                                     // 26

#ifndef SKYRIM_SUPPORT_AE
	private:
		static void* AllocateClone(std::size_t a_size) noexcept;

	public:
#endif
		// members
		float                                                     duration;                              // 50 - Duration of the transition.
		float                                                     toGeneratorStartTimeFraction;          // 54 - Initial local-time fraction of the to-generator.
		Flags                                                     flags;                                 // 58
		REX::EnumSet<EndMode, std::int8_t>                        endMode;                               // 5A
		REX::EnumSet<hkbBlendCurveUtils::BlendCurve, std::int8_t> blendCurve;                            // 5B
		std::uint32_t                                             pad5C;                                 // 5C
		hkbGenerator*                                             fromGenerator;                         // 60
		hkbGenerator*                                             toGenerator;                           // 68
		hkArray<hkQsTransform>                                    characterPoseAtBeginningOfTransition;  // 70
		float                                                     timeRemaining;                         // 80
		float                                                     timeInTransition;                      // 84
		bool                                                      applySelfTransition;                   // 88
		bool                                                      initializeCharacterPose;               // 89
		std::uint8_t                                              pad8A[6];                              // 8A
	};
	static_assert(offsetof(hkbBlendingTransitionEffect, duration) == 0x50);
	static_assert(offsetof(hkbBlendingTransitionEffect, flags) == 0x58);
	static_assert(offsetof(hkbBlendingTransitionEffect, blendCurve) == 0x5B);
	static_assert(offsetof(hkbBlendingTransitionEffect, fromGenerator) == 0x60);
	static_assert(offsetof(hkbBlendingTransitionEffect, characterPoseAtBeginningOfTransition) == 0x70);
	static_assert(offsetof(hkbBlendingTransitionEffect, applySelfTransition) == 0x88);
	static_assert(offsetof(hkbBlendingTransitionEffect, timeRemaining) == 0x80);
	static_assert(offsetof(hkbBlendingTransitionEffect, timeInTransition) == 0x84);
	static_assert(sizeof(hkbBlendingTransitionEffect) == 0x90);
}
