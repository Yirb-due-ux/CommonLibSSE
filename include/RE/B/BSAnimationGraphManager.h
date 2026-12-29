#pragma once

#include "RE/B/BSAtomic.h"
#include "RE/B/BSFixedString.h"
#include "RE/B/BSIntrusiveRefCounted.h"
#include "RE/B/BSTArray.h"
#include "RE/B/BSTEvent.h"
#include "RE/B/BSTSmartPointer.h"

namespace RE
{
	class BSAnimationGraphChannel;
	class BShkbAnimationGraph;
	struct BSAnimationGraphEvent;

	union hkbVariableValue
	{
		bool         b;
		std::int32_t i;
		float        f;
	};
	static_assert(sizeof(hkbVariableValue) == 0x4);

	struct AnimVariableCacheInfo
	{
	public:
		// members
		BSFixedString     variableName;  // 00
		hkbVariableValue* variable;      // 08
	};
	static_assert(sizeof(AnimVariableCacheInfo) == 0x10);

	struct BSAnimationGraphVariableCache
	{
	public:
		// members
		BSTArray<AnimVariableCacheInfo> variableCache;  // 00
		mutable BSSpinLock              updateLock;     // 18
#ifdef SKYRIM_SUPPORT_AE
		mutable BSSpinLock graphLock;  // 20
#endif
		BSTSmartPointer<BShkbAnimationGraph> animationGraph;  // 28 - smart ptr
	};
#ifndef SKYRIM_SUPPORT_AE
	static_assert(sizeof(BSAnimationGraphVariableCache) == 0x28);
#else
	static_assert(sizeof(BSAnimationGraphVariableCache) == 0x30);
#endif

	BSSmartPointer(BSAnimationGraphManager);

	class BSAnimationGraphManager :
		public BSTEventSink<BSAnimationGraphEvent>,  // 00
		public BSIntrusiveRefCounted                 // 08
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSAnimationGraphManager;
		inline static constexpr auto VTABLE = VTABLE_BSAnimationGraphManager;

		struct AnimationVariable
		{
		public:
			union Value
			{
				bool         b;
				std::int32_t i;
				float        f;
			};
			static_assert(sizeof(Value) == 0x4);

			// members
			BSFixedString name;   // 00
			Value*        value;  // 08
		};
		static_assert(sizeof(AnimationVariable) == 0x10);

#ifndef SKYRIM_SUPPORT_AE
		// Borrow the slot under dependentManagerLock. SE AE35A7 stores the link request
		// even for an empty channel list (AE40DA). AE1CD0 releases either kind of slot.
		class DependentManager
		{
		public:
			[[nodiscard]] bool HasChannelLinkFlag() const noexcept { return (taggedPointer & 1) != 0; }

			[[nodiscard]] BSAnimationGraphManager* get() const noexcept
			{
				return reinterpret_cast<BSAnimationGraphManager*>(taggedPointer & ~std::uintptr_t{ 1 });
			}

			explicit                 operator bool() const noexcept { return get() != nullptr; }
			BSAnimationGraphManager* operator->() const noexcept { return get(); }

		private:
			// Keep the slot trivially copyable for layout inspection, but disallow copying
			// a borrowed slot out of the array through its public interface.
			DependentManager(const DependentManager&) = default;
			DependentManager& operator=(const DependentManager&) = delete;

			std::uintptr_t taggedPointer;
		};
		static_assert(sizeof(DependentManager) == 0x08);

		struct ClipData
		{
			BSFixedString clipName;       // 00
			float         playbackSpeed;  // 08
			float         unk0C;          // 0C
			float         unk10;          // 10
			float         unk14;          // 14
			bool          isMirrored;     // 18
			std::uint8_t  pad19[7];       // 19
		};
		static_assert(offsetof(ClipData, clipName) == 0x00);
		static_assert(offsetof(ClipData, playbackSpeed) == 0x08);
		static_assert(offsetof(ClipData, isMirrored) == 0x18);
		static_assert(sizeof(ClipData) == 0x20);

		// Use on the game's animation query path with live scrap arrays. Negative indices select
		// the active graph. Clips are appended and the project can change even on failure.
		bool QueryAnimations(float a_timeOffset, BSFixedString& a_project, BSScrapArray<ClipData>& a_clips, std::int32_t a_graphIndex)
		{
			using func_t = bool (*)(BSAnimationGraphManager*, float, BSFixedString&, BSScrapArray<ClipData>&, std::int32_t);
			static REL::Relocation<func_t> query{ REL::ID(62431) };  // QueryAnimations by time, SE 0xAE2E80
			return query(this, a_timeOffset, a_project, a_clips, a_graphIndex);
		}

		bool QueryAnimations(const BSScrapArray<BSFixedString>& a_events, std::int32_t a_graphIndex, BSFixedString& a_project, BSScrapArray<ClipData>& a_clips)
		{
			using func_t = bool (*)(BSAnimationGraphManager*, const BSScrapArray<BSFixedString>&, std::int32_t, BSFixedString&, BSScrapArray<ClipData>&);
			static REL::Relocation<func_t> query{ REL::ID(62432) };  // QueryAnimations by event, SE 0xAE2F80
			return query(this, a_events, a_graphIndex, a_project, a_clips);
		}
#endif

		~BSAnimationGraphManager() override;  // 00

		// override (BSTEventSink<BSAnimationGraphEvent>)
		BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent* a_event, BSTEventSource<BSAnimationGraphEvent>* a_eventSource) override;  // 01

		// members
		std::uint32_t                                       pad0C;           // 0C
		BSTArray<BSTSmartPointer<BSAnimationGraphChannel>>  boundChannels;   // 10
		BSTArray<BSTSmartPointer<BSAnimationGraphChannel>>  bumpedChannels;  // 28
		BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph>> graphs;          // 40
#ifndef SKYRIM_SUPPORT_AE
		BSTArray<DependentManager> subManagers;  // 58
#else
		BSTArray<BSAnimationGraphManagerPtr> subManagers;  // 58
#endif
		BSAnimationGraphVariableCache variableCache;         // 70
		mutable BSSpinLock            updateLock;            // 98
		mutable BSSpinLock            dependentManagerLock;  // A0
		std::uint32_t                 activeGraph;           // A8
		std::uint32_t                 generateDepth;         // AC
	};
#ifndef SKYRIM_SUPPORT_AE
	static_assert(offsetof(BSAnimationGraphManager, subManagers) == 0x58);
	static_assert(offsetof(BSAnimationGraphManager, updateLock) == 0x98);
	static_assert(offsetof(BSAnimationGraphManager, dependentManagerLock) == 0xA0);
	static_assert(offsetof(BSAnimationGraphManager, activeGraph) == 0xA8);
	static_assert(offsetof(BSAnimationGraphManager, generateDepth) == 0xAC);
	static_assert(sizeof(BSAnimationGraphManager) == 0xB0);
#else
	static_assert(sizeof(BSAnimationGraphManager) == 0xB8);
#endif
}
